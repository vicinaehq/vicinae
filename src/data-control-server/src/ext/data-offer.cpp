#include "data-offer.hpp"
#include "clipman.hpp"
#include <cerrno>
#include <cstring>
#include <iostream>
#include <poll.h>
#include <unistd.h>

namespace {
constexpr int RECEIVE_TIMEOUT_MS = 2000;
}

ExtDataOffer::ExtDataOffer(ext_data_control_offer_v1 *offer) : _offer(offer) {
  ext_data_control_offer_v1_add_listener(offer, &_listener, this);
}

const std::vector<std::string> &ExtDataOffer::mimes() const { return _mimes; }

void ExtDataOffer::offer(void *data, ext_data_control_offer_v1 *, const char *mime) {
  auto self = static_cast<ExtDataOffer *>(data); // NOLINT(cppcoreguidelines-pro-type-static-cast-downcast)

  self->_mimes.emplace_back(mime);
}

std::optional<std::string> ExtDataOffer::receive(const std::string &mime) {
  std::string data;
  int pipefd[2];

  if (pipe(pipefd) == -1) { throw std::runtime_error(std::string("Failed to pipe(): ") + strerror(errno)); }

  ext_data_control_offer_v1_receive(_offer, mime.c_str(), pipefd[1]);
  // Important, otherwise we will block on read forever
  ExtClipman::instance()->flush();
  close(pipefd[1]);

  pollfd pfd{.fd = pipefd[0], .events = POLLIN, .revents = 0};
  bool complete = false;

  for (;;) {
    int const ready = poll(&pfd, 1, RECEIVE_TIMEOUT_MS);

    if (ready < 0 && errno == EINTR) continue;
    if (ready == 0) std::cerr << "Timed out receiving " << mime << " from the selection source\n";
    if (ready <= 0) break;

    ssize_t const rc = read(pipefd[0], _buf, sizeof(_buf));

    if (rc == -1) perror("failed to read read end of the pipe");
    if (rc <= 0) {
      complete = rc == 0;
      break;
    }

    data += std::string_view(_buf, rc);
  }

  close(pipefd[0]);

  if (!complete) return std::nullopt;

  return data;
}

ExtDataOffer::~ExtDataOffer() {
  if (_offer) { ext_data_control_offer_v1_destroy(_offer); }
}
