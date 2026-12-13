#include <unistd.h>
#include "hypr-listener.hpp"
#include "utils.hpp"
#include <qlogging.h>
#include <filesystem>
#include <qsocketnotifier.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <QDebug>
#include <ranges>

using namespace Hyprland;

namespace fs = std::filesystem;

EventListener::EventListener() {
  connect(m_notifier, &QSocketNotifier::activated, this, &EventListener::handleRead);
}

bool EventListener::start() {
  auto his = getenv("HYPRLAND_INSTANCE_SIGNATURE");

  if (!his) { qWarning() << "Hyprctl::execute() failed: HYPRLAND_INSTANCE_SIGNATURE is not set"; }

  fs::path rundir = "/tmp";

  if (auto p = getenv("XDG_RUNTIME_DIR")) rundir = p;

  fs::path const sockPath = rundir / "hypr" / his / ".socket2.sock";
  int const sock = socket(AF_UNIX, SOCK_STREAM, 0);

  if (sock < 0) {
    qWarning() << "Hyprctl::execute() failed: socket() =>" << strerror(errno);
    return {};
  }

  struct sockaddr_un serverAddr;

  memset(&serverAddr, 0, sizeof(serverAddr));
  serverAddr.sun_family = AF_UNIX;
  strncpy(serverAddr.sun_path, sockPath.c_str(), sizeof(serverAddr.sun_path) - 1);

  if (::connect(sock, reinterpret_cast<sockaddr *>(&serverAddr), sizeof(serverAddr)) < 0) {
    qWarning() << "Hyprland::EventListener failed: connect() =>" << strerror(errno);
    close(sock);
    return false;
  }

  m_notifier->setSocket(sock);
  m_notifier->setEnabled(true);

  return true;
}

void EventListener::processEvent(const std::string &event) {
  auto ss = ranges_to<std::vector>(std::views::split(event, std::string_view(">>")));

  if (ss.size() != 2) {
    qWarning() << "Hyprland event socket sent a malformed invalid event" << event.c_str();
    return;
  }

  const auto name = std::string_view(ss.front().begin(), ss.front().end());
  const auto value = std::string_view(ss.back().begin(), ss.back().end());

  if (name == "openwindow") {
    emit openwindow("", "", "", "");
  } else if (name == "closewindow") {
    emit closewindow("");
  } else if (name == "activewindowv2") {
    // also sent when the title of the active window changes
    if (value == m_activeWindow) return;
    m_activeWindow = value;
    emit activewindowchanged();
  }
}

void EventListener::handleRead() {
  int const fd = m_notifier->socket();
  int rc = 0;

  while ((rc = recv(fd, &m_buf, m_buf.size(), MSG_NOSIGNAL | MSG_DONTWAIT)) > 0) {
    m_message += {m_buf.data(), static_cast<size_t>(rc)};
    auto pos = std::string::npos;

    while ((pos = m_message.find('\n')) != std::string::npos) {
      processEvent(m_message.substr(0, pos));
      m_message = m_message.substr(pos + 1);
    }
  }
}
