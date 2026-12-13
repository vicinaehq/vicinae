#pragma once
#include "codegen.hpp"
#include <algorithm>
#include <common/enumerate.hpp>
#include <format>
#include <fstream>
#include <iomanip>
#include <sstream>
#include "../utils.hpp"
#include <stdexcept>
#include <utility>
#include <variant>
#include <ranges>

constexpr const auto COMMON = R"(
struct JsonRpcRequest {
  std::string jsonrpc;
  std::string method;
  int id;
  glz::raw_json params;
};

struct JsonRpcNotification {
  std::string jsonrpc;
  std::string method;
  glz::raw_json params;
};

struct JsonRpcErrorResponse {
  std::string jsonrpc;
  std::string method;
  int id;
  std::string error;
};

struct JsonRpcResponse {
  int id;
  std::string jsonrpc;
  glz::raw_json result;
};

using RpcMessage = std::variant<JsonRpcResponse, JsonRpcErrorResponse, JsonRpcNotification, JsonRpcRequest>;
using IncomingJsonRpcMessage = std::variant<JsonRpcRequest, JsonRpcNotification>;
using OutgoingJsonRpcMessage = std::variant<JsonRpcResponse, JsonRpcNotification, JsonRpcErrorResponse>;

class AbstractTransport {
public:
  // Transports are bound to a single peer.
  virtual void send(std::string_view data) = 0;
  virtual ~AbstractTransport() = default;
};

class AbstractLogger {
	public:
		virtual ~AbstractLogger() = default;
		virtual void onRequest(std::string_view method) = 0;
		virtual void onResponse(std::string_view method, bool ok, double latencyMs) = 0;
		virtual void onEvent(std::string_view method) = 0;
};
)";

constexpr const auto clientCode = R"(
struct RpcIncomingMessage {
  std::optional<int> id;
  std::optional<std::string> method;
  std::optional<std::string> error;
  glz::raw_json result;
  glz::raw_json params;
};

class RpcTransport {
  template <typename T> using Result = std::expected<T, std::string>;

  using Clock = std::chrono::steady_clock;
  using ResponseHandler = std::function<void(Result<std::string_view>)>;

  struct PendingRequest {
    std::string method;
    ResponseHandler handler;
    Clock::time_point sentAt;
  };

public:
  RpcTransport(AbstractTransport &transport) : m_transport(transport) {}

  void setLogger(AbstractLogger* logger) {
    m_logger = logger;
  }

  std::expected<void, std::string> dispatchMessage(std::string_view data);

  // Defined in the generated source file, which is the only place that instantiates them.
  template <typename T, typename U>
  QFuture<std::expected<T, std::string>> request(std::string_view method, const U &params);

  template <typename T>
  void subscribe(std::string_view method, std::function<void(const Result<T> &result)> cb);

  std::expected<void, std::string> sendMessage(const IncomingJsonRpcMessage &msg);

private:
  AbstractLogger* m_logger = nullptr;
  int m_id = 1;
  std::unordered_map<std::string, std::vector<ResponseHandler>> m_handlers;
  std::unordered_map<int, PendingRequest> m_requestMap;
  AbstractTransport &m_transport;
  std::string m_buf;
};

)";

constexpr const auto clientImpl = R"(
std::expected<void, std::string> RpcTransport::dispatchMessage(std::string_view data) {
  RpcIncomingMessage msg;

  if (auto const error = glz::read<glz::opts{.error_on_unknown_keys = false}>(msg, data)) { return std::unexpected(glz::format_error(error)); }

  if (msg.id) {
    if (auto it = m_requestMap.find(*msg.id); it != m_requestMap.end()) {
      auto latencyMs = std::chrono::duration<double, std::milli>(Clock::now() - it->second.sentAt).count();
      if (msg.error) {
        if (m_logger) m_logger->onResponse(it->second.method, false, latencyMs);
        it->second.handler(std::unexpected(*msg.error));
      } else {
        if (m_logger) m_logger->onResponse(it->second.method, true, latencyMs);
        it->second.handler(std::move(msg.result.str));
      }
      m_requestMap.erase(it);
    }
  } else if (msg.method) {
    if (m_logger) m_logger->onEvent(*msg.method);
    if (auto it = m_handlers.find(*msg.method); it != m_handlers.end()) {
      for (const auto &handler : it->second) {
        handler(msg.params.str);
      }
    }
  }

  return {};
}

template <typename T, typename U>
QFuture<std::expected<T, std::string>> RpcTransport::request(std::string_view method, const U &params) {
  using Promise = QPromise<Result<T>>;

  if (auto const error = glz::write_json(params, m_buf)) {
    return QtFuture::makeReadyValueFuture<Result<T>>(std::unexpected(glz::format_error(error)));
  }

  int id = m_id++;
  auto sendRes = sendMessage(JsonRpcRequest{.jsonrpc = "2.0", .method = std::string{method}, .id = id, .params = m_buf});

  if (!sendRes)
    return QtFuture::makeReadyValueFuture<Result<T>>(std::unexpected(std::move(sendRes).error()));

  if (m_logger) m_logger->onRequest(method);

  auto promise = std::make_shared<Promise>();
  auto future = promise->future();
  ResponseHandler handler = [promise](Result<std::string_view> data) {
    if constexpr (std::is_void_v<T>) {
      if (data) promise->addResult({});
      else promise->addResult(std::unexpected(data.error()));
    } else {
      auto value = data.and_then([](std::string_view data) -> Result<T> {
        T payload;
        if (auto const error = glz::read_json(payload, data)) {
          return std::unexpected(glz::format_error(error));
        }
        return payload;
      });

      promise->addResult(std::move(value));
    }
    promise->finish();
  };

  m_requestMap.insert({id, PendingRequest{std::string{method}, handler, Clock::now()}});

  return future;
}

template <typename T>
void RpcTransport::subscribe(std::string_view method, std::function<void(const Result<T> &result)> cb) {
  auto handler = [cb = std::move(cb)](Result<std::string_view> data) {
    if constexpr (std::is_void_v<T>) {
      if (data) cb({});
      else cb(std::unexpected(data.error()));
    } else {
      auto value = data.and_then([](std::string_view data) -> Result<T> {
        T payload;
        if (auto const error = glz::read_json(payload, data)) {
          return std::unexpected(glz::format_error(error));
        }
        return payload;
      });

      cb(value);
    }
  };

  if (auto it = m_handlers.find(std::string{method}); it != m_handlers.end()) {
    it->second.emplace_back(handler);
  } else {
    m_handlers[std::string{method}] = {handler};
  }
}

std::expected<void, std::string> RpcTransport::sendMessage(const IncomingJsonRpcMessage &msg) {
  if (auto const res = glz::write_json(msg, m_buf)) { return std::unexpected(glz::format_error(res)); }

  m_transport.send(m_buf);
  return {};
}
)";

constexpr const auto BASE = R"(

template <typename T>
struct Result {
	using Type = std::expected<T, std::string>;
	using Future = QFuture<Type>;

	static Future ok(T value) {
		return QtFuture::makeReadyValueFuture<Type>(std::move(value));
	}

	static Future fail(std::string error) {
		return QtFuture::makeReadyValueFuture<Type>(std::unexpected(std::move(error)));
	}
};

template <>
struct Result<void> {
	using Type = std::expected<void, std::string>;
	using Future = QFuture<Type>;

	static Future ok() {
		return QtFuture::makeReadyValueFuture<Type>({});
	}

	static Future fail(std::string error) {
		return QtFuture::makeReadyValueFuture<Type>(std::unexpected(std::move(error)));
	}
};

static constexpr std::chrono::milliseconds DEFAULT_CALL_TIMEOUT{5000};

struct RpcIncomingMessage {
  std::optional<int> id;
  std::optional<std::string> method;
  std::optional<std::string> error;
  glz::raw_json result;
  glz::raw_json params;
};

// The member templates are defined in the generated source file, which is the only place that instantiates them.
class RpcTransport {
	using CallHandler = std::function<void(std::expected<std::string_view, std::string>)>;

	public:
		RpcTransport(AbstractTransport& transport): m_transport(transport) {}
		RpcTransport(const RpcTransport&) = delete;
		RpcTransport& operator=(const RpcTransport&) = delete;
		~RpcTransport();

		// Call a method implemented by the peer.
		template <typename T, typename U>
		typename Result<T>::Future call(std::string_view method, const U& params, std::chrono::milliseconds timeout);

		void resolveCall(int id, std::optional<std::string> error, std::string_view result);

		template <typename T>
		void notify(std::string_view method, const T& params);

		template <typename T>
		void reply(int id, const T& result);

		void replyError(int id, const std::string& error);

	private:
		void failCall(int id, std::string error);

		template <typename M>
		void send(const M& msg);

		AbstractTransport& m_transport;
		QObject m_timerContext;
		std::unordered_map<int, CallHandler> m_pendingCalls;
		int m_callId = 1;
};

class EventEmitter: public QObject {
	public:
		EventEmitter(RpcTransport& transport): m_transport(transport) {
		}

		void setLogger(AbstractLogger* logger) { m_logger = logger; }

		template <typename T>
		void emitEvent(std::string_view name, const T& params);

		template <typename T, typename U>
		typename Result<T>::Future callMethod(std::string_view name, const U& params, std::chrono::milliseconds timeout);

	private:
		AbstractLogger* m_logger = nullptr;
		RpcTransport& m_transport;
};

template <typename T, typename U>
concept DerivedFrom = std::derived_from<T, U>;
)";

constexpr const auto BASE_IMPL = R"(
RpcTransport::~RpcTransport() {
	for (auto& handler : std::exchange(m_pendingCalls, {}) | std::views::values) {
		handler(std::unexpected("Connection closed"));
	}
}

template <typename T, typename U>
typename Result<T>::Future RpcTransport::call(std::string_view method, const U& params, std::chrono::milliseconds timeout) {
	std::string paramsBuf;
	if (auto const error = glz::write_json(params, paramsBuf)) {
		return Result<T>::fail(glz::format_error(error));
	}

	const int id = m_callId++;
	auto promise = std::make_shared<QPromise<typename Result<T>::Type>>();
	auto future = promise->future();

	promise->start();
	m_pendingCalls.insert({id, [promise](std::expected<std::string_view, std::string> data) {
		if constexpr (std::is_void_v<T>) {
			if (data) promise->addResult({});
			else promise->addResult(std::unexpected(std::move(data).error()));
		} else {
			promise->addResult(data.and_then([](std::string_view data) -> typename Result<T>::Type {
				T payload;
				if (auto const error = glz::read<glz::opts{.error_on_unknown_keys = false}>(payload, data)) {
					return std::unexpected(glz::format_error(error));
				}
				return payload;
			}));
		}
		promise->finish();
	}});

	send(JsonRpcRequest{.jsonrpc = "2.0", .method = std::string{method}, .id = id, .params = std::move(paramsBuf)});

	QTimer::singleShot(timeout, &m_timerContext, [this, id, method = std::string{method}]() {
		failCall(id, std::format("{} timed out", method));
	});

	return future;
}

void RpcTransport::resolveCall(int id, std::optional<std::string> error, std::string_view result) {
	auto it = m_pendingCalls.find(id);

	if (it == m_pendingCalls.end()) return;

	auto handler = std::move(it->second);
	m_pendingCalls.erase(it);

	if (error) handler(std::unexpected(std::move(*error)));
	else handler(result);
}

template <typename T>
void RpcTransport::notify(std::string_view method, const T& params) {
	std::string paramsBuf;
	{
	[[maybe_unused]] auto res = glz::write_json(params, paramsBuf);
	}

	send(JsonRpcNotification{
		.jsonrpc = "2.0",
		.method = std::string{method},
		.params = paramsBuf
	});
}

template <typename T>
void RpcTransport::reply(int id, const T& result) {
	std::string resultBuf;
	{
	[[maybe_unused]] auto res = glz::write_json(result, resultBuf);
	}

	send(JsonRpcResponse{
		.id = id,
		.jsonrpc = "2.0",
		.result = resultBuf
	});
}

void RpcTransport::replyError(int id, const std::string& error) {
	send(JsonRpcErrorResponse{.jsonrpc = "2.0", .id = id, .error = error});
}

void RpcTransport::failCall(int id, std::string error) {
	auto it = m_pendingCalls.find(id);

	if (it == m_pendingCalls.end()) return;

	auto handler = std::move(it->second);
	m_pendingCalls.erase(it);
	handler(std::unexpected(std::move(error)));
}

template <typename M>
void RpcTransport::send(const M& msg) {
	std::string buf;
	[[maybe_unused]] auto res = glz::write_json(msg, buf);
	m_transport.send(buf);
}

template <typename T>
void EventEmitter::emitEvent(std::string_view name, const T& params) {
	if (m_logger) m_logger->onEvent(name);
	m_transport.notify(name, params);
}

template <typename T, typename U>
typename Result<T>::Future EventEmitter::callMethod(std::string_view name, const U& params, std::chrono::milliseconds timeout) {
	return m_transport.call<T>(name, params, timeout);
}
)";

class GlazeQtGenerator : public AbstractCodeGenerator {
  std::string name() const override { return "glaze-qt"; }

  static std::string_view serializeTypenameImpl(const TypeValue &value) {
    auto const visitor =
        overloads{[](TypeStruct *s) { return s->name; }, [](const EnumValue &e) { return e.name; },
                  [](PrimitiveType type) -> std::string_view {
                    switch (type) {
                    case PrimitiveType::Void:
                      return "void";
                    case PrimitiveType::Boolean:
                      return "bool";
                    case PrimitiveType::Int:
                      return "int32_t";
                    case PrimitiveType::UInt:
                      return "uint32_t";
                    case PrimitiveType::Double:
                      return "double";
                    case PrimitiveType::String:
                      return "std::string";
                    case PrimitiveType::Any:
                      return "glz::generic";
                    default:
                      std::unreachable();
                    }
                  }};

    return std::visit(visitor, value.data);
  }

  static std::string serializeTypename(const TypeValue &value) {
    std::string s{serializeTypenameImpl(value)};

    if (value.isArray) { s = std::format("std::vector<{}>", s); }
    if (value.isOptional) { s = std::format("std::optional<{}>", s); }

    return s;
  }

  static std::string abstractName(std::string_view className) { return std::format("Abstract{}", className); }

  static std::string constRef(const TypeValue &value) {
    return std::string{"const "} + serializeTypename(value) + "&";
  }

  static std::string serializeEnumGlazeMeta(std::string_view ns, const EnumValue &e) {
    std::ostringstream oss;

    oss << "template <>";
    oss << "struct glz::meta<" << ns << "::" << e.name << "> {\n";
    oss << "\tusing enum " << ns << "::" << e.name << ";\n";
    oss << "\tstatic constexpr auto value = glz::enumerate(";

    for (const auto &[idx, v] : vicinae::enumerate(e.values)) {
      if (idx > 0) oss << ", ";
      oss << v;
    }

    oss << ");";
    oss << "\n};\n";

    return oss.str();
  }

  static std::string serializeEnumGlazeMetas(std::string_view ns, std::span<EnumValue const> ee) {
    std::ostringstream oss;
    for (const auto &e : ee) {
      oss << serializeEnumGlazeMeta(ns, e);
    }
    return oss.str();
  }

  static std::string serializeEnum(const EnumValue &e) {
    std::ostringstream oss;

    oss << "enum class " << e.name << " {\n";
    for (const auto &v : e.values) {
      oss << "\t" << v << ",\n";
    }

    oss << "\n};\n";

    return oss.str();
  }

  static std::string emitSignature(const Event &event, std::string_view qualifier) {
    std::ostringstream oss;
    oss << "void " << qualifier << "emit" << event.name << "(";
    for (const auto &[idx, param] : event.params | vicinae::enumerate) {
      if (idx > 0) oss << ", ";
      oss << constRef(param.type) << " " << param.name;
    }
    oss << ")";
    return oss.str();
  }

  static std::string callSignature(const Method &m, std::string_view qualifier, bool withDefault) {
    std::ostringstream oss;
    oss << "Result<" << serializeTypename(m.returnType) << ">::Future " << qualifier << "call" << m.name
        << "(";
    for (const auto &param : m.params) {
      oss << constRef(param.type) << " " << param.name << ", ";
    }
    oss << "std::chrono::milliseconds timeout" << (withDefault ? " = DEFAULT_CALL_TIMEOUT" : "") << ")";
    return oss.str();
  }

  static std::string serializeService(const Service &s) {
    std::ostringstream oss;

    oss << "class " << abstractName(s.name) << ": public EventEmitter {\n";
    oss << "\tpublic:\n";
    oss << "\t" << abstractName(s.name) << "(RpcTransport& transport): EventEmitter(transport) {}\n\n";

    for (const auto &method : s.methods) {
      oss << "\t" << "virtual " << "Result<" << serializeTypename(method.returnType) << ">::Future "
          << method.name << "(";
      for (const auto &[idx, param] : method.params | vicinae::enumerate) {
        if (idx > 0) oss << ", ";
        oss << serializeTypename(param.type) << " " << param.name;
      }
      oss << ") = 0;\n";
    }

    for (const auto &event : s.events) {
      oss << "\t" << emitSignature(event, "") << ";\n";
    }

    for (const auto &m : s.clientMethods) {
      oss << "\t" << callSignature(m, "", true) << ";\n";
    }

    oss << "\n};\n";

    return oss.str();
  }

  static std::string serializeServiceImpl(const Service &s) {
    std::ostringstream oss;
    auto const qualifier = abstractName(s.name) + "::";

    for (const auto &event : s.events) {
      oss << emitSignature(event, qualifier) << " {\n";
      std::string methodId = std::format("{}/{}", s.name, event.name);
      oss << "\temitEvent(" << std::quoted(methodId) << ", " << getMethodParamName(s.name, event.name) << "{";
      for (const auto &[idx, param] : event.params | vicinae::enumerate) {
        if (idx > 0) oss << ", ";
        oss << "." << param.name << " = " << param.name;
      }
      oss << "});\n}\n\n";
    }

    for (const auto &m : s.clientMethods) {
      oss << callSignature(m, qualifier, false) << " {\n";
      std::string methodId = std::format("{}/{}", s.name, m.name);
      oss << "\treturn callMethod<" << serializeTypename(m.returnType) << ">(" << std::quoted(methodId)
          << ", " << getMethodParamName(s.name, m.name) << "{";
      for (const auto &[idx, param] : m.params | vicinae::enumerate) {
        if (idx > 0) oss << ", ";
        oss << "." << param.name << " = " << param.name;
      }
      oss << "}, timeout);\n}\n\n";
    }

    return oss.str();
  }

  static bool isAny(const TypeValue &value) {
    auto const *primitive = std::get_if<PrimitiveType>(&value.data);
    return primitive && *primitive == PrimitiveType::Any;
  }

  static bool usesAny(const Tree &ast) {
    auto const anyParam = [](const auto &params) {
      return std::ranges::any_of(params, [](const MethodParameter &p) { return isAny(p.type); });
    };
    auto const anyMethod = [&](const Method &m) { return isAny(m.returnType) || anyParam(m.params); };

    for (const auto &st : ast.structs) {
      if (std::ranges::any_of(st->fields, [](const auto &f) { return isAny(f.type); })) return true;
    }
    for (const auto &svc : ast.services) {
      if (std::ranges::any_of(svc->methods, anyMethod) || std::ranges::any_of(svc->clientMethods, anyMethod))
        return true;
      if (std::ranges::any_of(svc->events, [&](const Event &e) { return anyParam(e.params); })) return true;
    }
    return false;
  }

  static std::string_view headerIncludes(const Tree &ast) {
    return usesAny(ast) ? "#include <glaze/core/common.hpp>\n#include <glaze/json/generic.hpp>\n"
                        : "#include <glaze/core/common.hpp>\n";
  }

  // <name>[?]:<type>
  static void serializeTypeExpression(std::ofstream &ofs, const TypeStruct &s) {}

  static std::string serializeType(const TypeStruct &s) {
    std::ostringstream oss;

    oss << "struct " << s.name << " {\n";

    for (const auto &field : s.fields) {
      oss << "\t";
      oss << serializeTypename(field.type);
      oss << " " << field.name << ";\n";
    }

    oss << "\n};\n";

    return oss.str();
  }

  static std::string getMethodParamName(std::string_view serviceName, std::string_view mname) {
    return std::format("{}_{}_Params", serviceName, mname);
  }

  static std::string serializeEventParams(std::string_view serviceName, const Event &e) {
    return serializeMethodParams(serviceName,
                                 {.name = e.name, .params = e.params, .returnType = {PrimitiveType::Void}});
  }

  static std::string serializeMethodParams(std::string_view serviceName, const Method &method) {
    std::ostringstream oss;

    oss << "struct " << getMethodParamName(serviceName, method.name) << " {\n";

    for (const auto &param : method.params) {
      oss << "\t" << serializeTypename(param.type) << " " << param.name << ";\n";
    }

    oss << "\n};\n";

    return oss.str();
  }

  static void generateTypes(std::ostringstream &oss, const Tree &ast) {
    for (const auto &s : ast.enums) {
      oss << serializeEnum(s) << "\n";
    }

    for (const auto &s : ast.structs) {
      oss << serializeType(*s) << "\n";
    }

    for (const auto &s : ast.services) {
      for (const auto &e : s->events) {
        oss << serializeEventParams(s->name, e);
      }

      for (const auto &m : s->methods) {
        oss << serializeMethodParams(s->name, m);
      }

      for (const auto &m : s->clientMethods) {
        oss << serializeMethodParams(s->name, m);
      }
    }
  }

  static std::string_view stripExtension(std::string_view path) {
    auto const pos = path.find_last_of('.');
    if (pos != std::string_view::npos) return path.substr(0, pos);
    return path;
  }

  static std::string makeFunctionSignature(std::string_view name, std::span<MethodParameter const> params,
                                           const TypeValue &value) {
    std::ostringstream oss;

    oss << serializeTypename(value) << " " << name << "(";
    for (const auto &[idx, p] : params | vicinae::enumerate) {
      if (idx > 0) oss << ", ";
      oss << serializeTypename(p.type) << " " << p.name;
    }
    oss << ")";

    return oss.str();
  }

  static std::string ns(const CodegenOptions &opts) {
    return opts.generationNamespace.value_or(std::string{stripExtension(opts.file.filename().string())});
  }

  static std::string serviceMethodSignature(const Service &s, const Method &m, std::string_view qualifier) {
    std::ostringstream oss;
    oss << "QFuture<std::expected<" << serializeTypename(m.returnType) << ", std::string>> " << qualifier
        << m.name << "(";
    for (const auto &[idx, param] : m.params | vicinae::enumerate) {
      if (idx > 0) { oss << ", "; }
      oss << constRef(param.type) << " " << param.name;
    }
    oss << ")";
    return oss.str();
  }

public:
  std::string generateClient(const Tree &ast, const CodegenOptions &opts) override {
    std::ostringstream oss;

    oss << R"(
#pragma once
#include <chrono>
#include <concepts>
#include <cstdint>
#include <expected>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>
#include <QFuture>
#include <QObject>
)" << headerIncludes(ast);

    auto const ns = GlazeQtGenerator::ns(opts);

    for (const auto &s : ast.services) {
      if (!s->clientMethods.empty())
        throw std::runtime_error(
            std::format("{}: client methods are not supported by the glaze-qt client generator", s->name));
    }

    oss << "namespace " << ns << " {\n";

    oss << COMMON << clientCode;

    generateTypes(oss, ast);

    for (const auto &s : ast.services) {
      oss << "class " << s->name << "Service: public QObject {\n";
      if (!s->events.empty()) {
        oss << "\tQ_OBJECT\n\tsignals:\n";
        for (const auto &e : s->events) {
          oss << "\t\t" << makeFunctionSignature(e.name, e.params, TypeValue{.data = PrimitiveType::Void})
              << " const;\n";
        }
      }

      oss << "\tpublic:\n";
      oss << "\t" << s->name << "Service(RpcTransport& transport);\n";

      for (const auto &m : s->methods) {
        oss << "\t" << serviceMethodSignature(*s, m, "") << ";\n";
      }

      oss << "private:\n";
      oss << "RpcTransport& m_transport;";
      oss << "};\n";
    }

    oss << "class Client: public QObject {";
    oss << "\tpublic:\n";

    oss << "\tClient(RpcTransport& transport): m_transport(transport)";

    for (const auto &s : ast.services) {
      oss << ", m_" << s->name << "(new " << s->name << "Service(transport))";
    }

    oss << " {\n";
    for (const auto &s : ast.services) {
      oss << "\t\tm_" << s->name << "->setParent(this);\n";
    }
    oss << "}\n";

    oss << R"(
		void setLogger(AbstractLogger* logger) {
			m_transport.setLogger(logger);
		}

		std::expected<void, std::string> route(std::string_view data) {
			return m_transport.dispatchMessage(data);
		}
	)";

    // getters
    for (const auto &s : ast.services) {
      oss << "\t\t" << s->name << "Service* " << toCamelCase(std::string{s->name}) << "() const { return m_"
          << s->name << "; }\n";
    }

    oss << "\tprivate:";
    oss << "\t\tRpcTransport& m_transport;";

    for (const auto &s : ast.services) {
      oss << "\t\t" << s->name << "Service* " << "m_" << s->name << ";";
    }

    oss << "};";

    oss << "\n}"; // end namespace

    oss << serializeEnumGlazeMetas(ns, ast.enums);

    return oss.str();
  }

  std::optional<std::string> generateClientSource(const Tree &ast, const CodegenOptions &opts) override {
    std::ostringstream oss;
    auto const ns = GlazeQtGenerator::ns(opts);

    oss << "// Generated by figura: the JSON (de)serialization of the client, kept out of the header.\n";
    oss << "#include \"" << opts.headerName << "\"\n";
    oss << R"(#include <QPromise>
#include <glaze/json.hpp>
)";
    oss << "namespace " << ns << " {\n";
    oss << clientImpl;

    for (const auto &s : ast.services) {
      oss << s->name << "Service::" << s->name
          << "Service(RpcTransport& transport): m_transport(transport) {\n";
      for (const auto &m : s->events) {
        std::string methodId = std::format("{}/{}", s->name, m.name);
        oss << "\ttransport.subscribe<" << getMethodParamName(s->name, m.name) << ">("
            << std::quoted(methodId) << ", " << "[this](const auto& payload){ if (!payload) return; emit "
            << m.name << "(";
        for (const auto &[idx, param] : m.params | vicinae::enumerate) {
          if (idx > 0) { oss << ", "; }
          oss << "payload->" << param.name;
        }
        oss << ");});\n";
      }
      oss << "}\n\n";

      for (const auto &m : s->methods) {
        std::string methodId = std::format("{}/{}", s->name, m.name);
        oss << serviceMethodSignature(*s, m, std::format("{}Service::", s->name)) << " {\n";
        oss << "\treturn m_transport.request<" << serializeTypename(m.returnType) << ", "
            << getMethodParamName(s->name, m.name) << ">(" << std::quoted(methodId) << ", {";
        for (const auto &[idx, p] : m.params | vicinae::enumerate) {
          if (idx > 0) oss << ", ";
          oss << "." << p.name << " = " << p.name;
        }
        oss << "});\n}\n\n";
      }
    }

    oss << "}\n"; // end namespace
    return oss.str();
  }

  std::string generateServer(const Tree &ast, const CodegenOptions &opts) override {
    std::ostringstream oss;

    oss << R"(
#pragma once
#include <chrono>
#include <concepts>
#include <cstdint>
#include <expected>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>
#include <QFuture>
#include <QObject>
)" << headerIncludes(ast);

    auto const ns = GlazeQtGenerator::ns(opts);

    oss << "namespace " << ns << " {\n";
    oss << COMMON << BASE;

    generateTypes(oss, ast);

    for (const auto &s : ast.services) {
      oss << serializeService(*s) << "\n";
    }

    oss << "class Server: public QObject {\n";
    oss << "\tusing Clock = std::chrono::steady_clock;\n";
    oss << "\tpublic:\n";
    oss << "\tServer(RpcTransport& transport";

    for (const auto &s : ast.services) {
      oss << ", " << abstractName(s->name) << "* " << s->name;
    }

    oss << "): m_transport(transport)";

    for (const auto &s : ast.services) {
      oss << ", m_" << s->name << "(" << s->name << ")\n";
    }

    oss << "{\n";
    for (const auto &s : ast.services) {
      oss << "m_" << s->name << "->setParent(this);\n";
    }
    oss << "\n}\n";

    oss << R"(
	void setLogger(AbstractLogger* logger) {
		m_logger = logger;
		)";

    for (const auto &s : ast.services) {
      oss << "m_" << s->name << "->setLogger(logger);\n";
    }

    oss << R"(
	}

	void route(std::string_view data);
	)";

    for (const auto &s : ast.services) {
      oss << "\t" << abstractName(s->name) << "* " << s->name << "() const { return m_" << s->name
          << "; };\n";
    }

    oss << "private:\n";
    oss << R"(
	template <typename T>
	void replyWatcher(int id, std::string_view method, Clock::time_point sentAt, QFuture<T> future);

	template<typename T>
	void handleResult(int id, std::string_view method, Clock::time_point sentAt, QFuture<T> future);

	void dispatch(const JsonRpcRequest& req);
)";

    oss << "\tAbstractLogger* m_logger = nullptr;\n";
    oss << "\tRpcTransport& m_transport;\n";

    for (const auto &s : ast.services) {
      oss << "\t" << abstractName(s->name) << "* m_" << s->name << ";\n";
    }

    oss << "\n};\n";

    oss << "\n}"; // end namespace

    oss << serializeEnumGlazeMetas(ns, ast.enums);

    return oss.str();
  }

  std::optional<std::string> generateServerSource(const Tree &ast, const CodegenOptions &opts) override {
    std::ostringstream oss;
    auto const ns = GlazeQtGenerator::ns(opts);

    oss << "// Generated by figura: the JSON (de)serialization of the server, kept out of the header.\n";
    oss << "#include \"" << opts.headerName << "\"\n";
    oss << R"(#include <QFutureWatcher>
#include <QPromise>
#include <QTimer>
#include <format>
#include <ranges>
#include <glaze/json.hpp>
)";
    oss << "namespace " << ns << " {\n";
    oss << BASE_IMPL;

    for (const auto &s : ast.services) {
      oss << serializeServiceImpl(*s);
    }

    oss << R"(
void Server::route(std::string_view data) {
	RpcIncomingMessage msg;
	if (auto const error = glz::read<glz::opts{.error_on_unknown_keys = false}>(msg, data)) { return; }

	// error responses carry an empty method
	if (msg.method && !msg.method->empty()) {
		dispatch(JsonRpcRequest{.jsonrpc = "2.0", .method = std::move(*msg.method), .id = msg.id.value_or(0), .params = std::move(msg.params)});
		return;
	}

	if (msg.id) m_transport.resolveCall(*msg.id, std::move(msg.error), msg.result.str);
}

template <typename T>
void Server::replyWatcher(int id, std::string_view method, Clock::time_point sentAt, QFuture<T> future) {
	auto latencyMs = std::chrono::duration<double, std::milli>(Clock::now() - sentAt).count();
	auto result = future.result();
	if (!result) {
		if (m_logger) m_logger->onResponse(method, false, latencyMs);
		m_transport.replyError(id, result.error());
		return;
	}
	if (m_logger) m_logger->onResponse(method, true, latencyMs);
	if constexpr (std::is_void_v<typename T::value_type>) {
		m_transport.reply(id, nullptr);
	} else {
		m_transport.reply(id, *result);
	}
}

template<typename T>
void Server::handleResult(int id, std::string_view method, Clock::time_point sentAt, QFuture<T> future) {
	if (future.isFinished()) {
		replyWatcher(id, method, sentAt, future);
		return;
	}

	auto watcher = new QFutureWatcher<T>(this);
	auto methodStr = std::string{method};

	connect(watcher, &QFutureWatcherBase::finished, this, [this, id, methodStr, sentAt, watcher]() {
		replyWatcher(id, methodStr, sentAt, watcher->future());
		watcher->deleteLater();
	});
	watcher->setFuture(future);
}
)";

    oss << "void Server::dispatch(const JsonRpcRequest& req) {\n";
    oss << "\tauto sentAt = Clock::now();\n";
    oss << "\tif (m_logger) m_logger->onRequest(req.method);\n";

    bool firstMethod = true;
    for (const auto &s : ast.services) {
      for (const auto &m : s->methods) {
        std::string methodId = std::format("{}/{}", s->name, m.name);

        oss << "\t" << (firstMethod ? "if" : "} else if") << " (req.method == " << std::quoted(methodId)
            << ") {\n";
        firstMethod = false;
        oss << "\t\t" << getMethodParamName(s->name, m.name) << " payload;\n";
        oss << "\t\t[[maybe_unused]] auto res = glz::read_json(payload, req.params.str);\n";
        oss << "\t\t" << "handleResult(req.id, req.method, sentAt, " << "m_" << s->name << "->" << m.name
            << "(";
        for (const auto &[idx, param] : m.params | vicinae::enumerate) {
          if (idx > 0) oss << ", ";
          oss << "std::move(payload." << param.name << ")";
        }
        oss << "));\n";
      }
    }

    if (!firstMethod) oss << "\t}\n";
    oss << "}\n";

    oss << "}\n"; // end namespace
    return oss.str();
  }
};
