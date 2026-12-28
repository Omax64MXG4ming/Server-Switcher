#include "ServerManager.hpp"
#include "../data/ServerStorage.hpp"
#include <algorithm>
#include <cctype>
using namespace geode::prelude;
namespace neo::core {
ServerManager& ServerManager::get() {
  static ServerManager instance;
  return instance;
}

void ServerManager::initialize() {
  auto loaded = neo::data::ServerStorage::load();
  if (loaded.isOk()) {
    auto database = std::move(loaded).unwrap();
    m_servers = std::move(database.servers);
    m_activeServer = std::move(database.activeServer);
  } else { // php else?
    log::warn("[NeoGDPSwitcher] Configuration unavailable: {}",
      loaded.unwrapErr()
      );
    m_servers.clear();
    m_activeServer = "geometrydash";
  }
  if (!findServer("geometrydash")) {
    m_servers.insert(
      m_servers.begin(),
    {"geometrydash", "Geometry Dash","https://www.boomlings.com/database/",
      true
      }
      );
  }
  if (!findServer(m_activeServer)) {
    m_activeServer = "geometrydash";
  }
  
  auto result = persist();
  if (result.isErr()) {
    log::error("[NeoGDPSwitcher] Initialization failed: {}", result.unwrapErr()
      );
  }
  log::info(
    "[NeoGDPSwitcher] Active server: {}",
    m_activeServer
    );
}

const std::vector<ServerProfile>&ServerManager::getServers() const {
  return m_servers;
}

const ServerProfile* ServerManager::findServer(
const std::string& id) const {
  auto it = std::find_if(
  m_servers.begin(),
  m_servers.end(),
  [&](const auto& server) {
    return server.id == id;
  }
  );
  return it == m_servers.end() ? nullptr : &(*it);
}

const ServerProfile* ServerManager::getActiveServer() const {
  return findServer(m_activeServer);
}

const std::string& ServerManager::getActiveServerID() const {
  return m_activeServer;
}

std::string ServerManager::createID(const std::string& name) {
  std::string id;
  for (unsigned char c : name) {
    if (std::isalnum(c)) {
      id += static_cast<char>(std::tolower(c));
    } else if ((c == ' ' || c == '-' || c == '_') &&
      !id.empty() && id.back() != '-') {
      id += '-';
    }
  }
  
  while (!id.empty() && id.back() == '-') {
    id.pop_back();
  }
  if (id.empty()) { id = "custom-server"; }
  return id;
}

geode::Result<> ServerManager::persist() {
  return neo::data::ServerStorage::save({
    m_servers,
    m_activeServer
    });
}

asp::fs::Path ServerManager::getActiveGameManagerPath() const {
  return neo::data::ServerStorage::getGameManagerPath(
    m_activeServer
    );
}

asp::fs::Path ServerManager::getActiveLocalLevelsPath() const {
  return neo::data::ServerStorage::getLocalLevelsPath(
    m_activeServer
    );
}

geode::Result<> ServerManager::addServer(
const std::string& name, const std::string& databaseURL) {
  if (name.find_first_not_of(" \t\r\n") == std::string::npos) {
    return Err("Server name cannot be empty");
  } if (
    !databaseURL.starts_with("https://") && !databaseURL.starts_with("http://")) {
    return Err("Database URL must use HTTP or HTTPS");
  } if (
    databaseURL.find_first_of(" \t\r\n?#") != std::string::npos) {
    return Err("Invalid Database URL");
  }
  std::string url = databaseURL;
  while (!url.empty() && url.back() == '/') {
    url.pop_back();
  }
  url += '/';
  std::string id = createID(name);
  std::string baseID = id;
  unsigned int suffix = 2;
  while (findServer(id)) {
    id = baseID + "-" + std::to_string(suffix++);
  }
  m_servers.push_back({id, name, url,
    false
    });
  auto result = persist();
  if (result.isErr()) {
    m_servers.pop_back();
    return result;
  }
  return Ok();
}

geode::Result<> ServerManager::updateServer(
const std::string& id,
const std::string& name,
const std::string& databaseURL) {
  auto it = std::find_if(
  m_servers.begin(),
  m_servers.end(),
  [&](const auto& server) {
    return server.id == id;
  }
  );
  if (it == m_servers.end()) {
    return Err("Server not found");
  } if (it->isBuiltin) {
    return Err("The Geometry Dash server cannot be edited");
  } if (name.find_first_not_of(" \t\r\n") == std::string::npos) {
    return Err("Server name cannot be empty");
  } if (
    !databaseURL.starts_with("https://") &&
    !databaseURL.starts_with("http://")) {
    return Err("Database URL must use HTTP or HTTPS");
  } if (
    databaseURL.find_first_of(" \t\r\n?#") != std::string::npos) {
    return Err("Invalid Database URL");
  }
  
  std::string url = databaseURL;
  while (!url.empty() && url.back() == '/') { url.pop_back(); }
  url += '/';
  ServerProfile previous = *it;
  it->name = name;
  it->databaseURL = url;
  auto result = persist();
  if (result.isErr()) { 
    *it = std::move(previous);
    return result;
  }
  return Ok();
}

geode::Result<> ServerManager::setActiveServer(
const std::string& i) {
  if (!findServer(id)) {
    return Err("Server profile not found");
  }
  std::string previous = m_activeServer;
  m_activeServer = id;
  auto result = persist();
  if (result.isErr()) {
    m_activeServer = previous;
    return result;
  }
  return Ok();
}

geode::Result<> ServerManager::removeServer(
const std::string& id) {
  auto it = std::find_if(
  m_servers.begin(),
  m_servers.end(),
  [&](const auto& server) {
  return server.id == id;
  }
  );
  if (it == m_servers.end()) {
    return Err("Server not found");
  } if (it->isBuiltin) {
    return Err("Cannot remove the default server");
  }
  std::string previousActive = m_activeServer;
  if (m_activeServer == id) {
    m_activeServer = "geometrydash";
  }
  ServerProfile removed = *it;
  m_servers.erase(it);
  auto result = persist();
  if (result.isErr()) {
    m_servers.push_back(std::move(removed));
    m_activeServer = previousActive;
    return result;
  }
  return Ok();
}
}
