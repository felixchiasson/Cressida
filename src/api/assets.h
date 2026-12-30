#pragma once
#include "core/process/wake_event.h"
#include "media/animation.h"

#include <condition_variable>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <stop_token>
#include <string>
#include <thread>
#include <vector>

namespace api {
  // Stream a Discord attachment directly into the save dialog's temporary file.
  bool saveOriginalImage(const std::string& url, int fd, const std::function<bool()>& cancelled);
  struct Asset {
    std::string path;
    std::vector<unsigned char> bytes;
    std::shared_ptr<const media::Animation> animation;
    bool originalCopy = false;
  };
  // Public media only. Authentication is never attached to media requests.
  class Assets {
  public:
    using Loader = std::function<Asset(const std::string&, bool, std::stop_token)>;
    bool canPrefetch(const std::string& pendingPreview);

    Assets();
    explicit Assets(Loader loader);
    ~Assets();
    bool request(
        const std::string& path, bool videoPoster = false, bool timelineAnimation = false, bool originalCopy = false
    );
    void cancel(const std::string& path);
    std::vector<Asset> drain();
    int eventFd() const noexcept { return m_wake.fd(); }

  private:
    void run(std::stop_token stop);
    process::WakeEvent m_wake;
    std::mutex m_mutex;
    std::condition_variable_any m_ready, m_capacity;
    struct Request {
      std::string path;
      bool videoPoster = false;
      std::shared_ptr<std::stop_source> cancellation;
      bool timelineAnimation = false;
      bool originalCopy = false;
    };
    std::deque<Request> m_queue;
    std::map<std::string, std::shared_ptr<std::stop_source>> m_pending;
    std::vector<Asset> m_results;
    Loader m_loader;
    std::vector<std::jthread> m_workers;
  };
} // namespace api
