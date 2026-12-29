#include "HttpInterceptor.hpp" // ok no
#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>
#include "../core/ServerManager.hpp"
#include <array>
// dusvagfv
using namespace geode::prelude;
namespace neo::network {
static constexpr std::array<const char*, 4> DATABASE_PREFIXES = {
"https://www.boomlings.com/database/",
"http://www.boomlings.com/database/",
"https://boomlings.com/database/",
"http://boomlings.com/database/"
};

bool HttpInterceptor::isDatabaseRequest(const std::string& url) {
  for (auto prefix : DATABASE_PREFIXES) {
    if (url.starts_with(prefix)) {
      return true;
    }
  }
  return false;
}

std::string HttpInterceptor::rewriteURL(const std::string& originalURL) {
  auto const* server = neo::core::ServerManager::get().getActiveServer();
  if (!server || server->isBuiltin) {
    return originalURL;
  } for (auto prefix : DATABASE_PREFIXES) {
    const std::string base(prefix);
    
    if (originalURL.starts_with(base)) {
      auto endpoint = originalURL.substr(base.size());
      return server->databaseURL + endpoint;
    }
  }
  return originalURL;
}
}

class $modify(NeoGDPSwitcherHttpClient, CCHttpClient) {
void send(CCHttpRequest* request) {
  if (request) {
    const std::string originalURL = request->getUrl();
    const std::string newURL =
    neo::network::HttpInterceptor::rewriteURL(originalURL);
    
    if (newURL != originalURL) {
      log::info("[NeoGDPSwitcher] HTTP: {} -> {}",
        originalURL,
        newURL);
      request->setUrl(newURL.c_str());
    }
  }
  CCHttpClient::send(request);
}
};
