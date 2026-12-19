#include "ServerManager.hpp"

#include <algorithm>
#include <cctype>

using namespace geode::prelude;

namespace neo::server {

ServerManager& ServerManager::get() {
    static ServerManager instance;
    return instance;
}

void ServerManager::initialize() {
    auto loaded = neo::storage::ServerStorage::load();

    if (loaded.isOk()) {
        auto database = std::move(loaded).unwrap();

        m_servers = std::move(database.servers);
        m_activeServer = std::move(database.activeServer);
    }
    else {
        log::warn(
            "[NeoGDPSwitcher] Creating default profiles: {}",
            loaded.unwrapErr()
        );

        m_servers.clear();
        m_activeServer = "geometrydash";
    }

    // Ensure the built-in Geometry Dash profile exists.
    auto geometryDash = findServer("geometrydash");

    if (!geometryDash) {
        m_servers.insert(
            m_servers.begin(),
            {
                "geometrydash",
                "Geometry Dash",
                "https://boomlings.com/database/",
                true
            }
        );
    }

    // Validate active profile.
    if (!findServer(m_activeServer)) {
        m_activeServer = "geometrydash";
    }

    auto result = persist();

    if (result.isErr()) {
        log::error(
            "[NeoGDPSwitcher] Initialization failed: {}",
            result.unwrapErr()
        );
    }

    log::info(
        "[NeoGDPSwitcher] Active server: {}",
        m_activeServer
    );
}

const std::vector<ServerProfile>&
ServerManager::getServers() const {
    return m_servers;
}

const ServerProfile* ServerManager::findServer(
    const std::string& id
) const {
    auto it = std::find_if(
        m_servers.begin(),
        m_servers.end(),
        [&](auto const& server) {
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

std::string ServerManager::createID(
    const std::string& name
) {
    std::string id;

    for (unsigned char c : name) {
        if (std::isalnum(c)) {
            id += static_cast<char>(std::tolower(c));
        }
        else if (
            (c == ' ' || c == '-' || c == '_') &&
            !id.empty() &&
            id.back() != '-'
        ) {
            id += '-';
        }
    }

    while (!id.empty() && id.back() == '-') {
        id.pop_back();
    }

    if (id.empty()) {
        id = "custom-server";
    }

    return id;
}

geode::Result<> ServerManager::persist() {
    return neo::storage::ServerStorage::save({
        m_servers,
        m_activeServer
    });
}

geode::Result<> ServerManager::addServer(
    const std::string& name,
    const std::string& databaseURL
) {
    if (name.find_first_not_of(" \t\r\n") == std::string::npos) {
        return Err("Server name cannot be empty");
    }

    if (
        !databaseURL.starts_with("https://") &&
        !databaseURL.starts_with("http://")
    ) {
        return Err("Database URL must use HTTP or HTTPS");
    }

    if (
        databaseURL.find_first_of(" \t\r\n?#") !=
        std::string::npos
    ) {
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

    m_servers.push_back({
        id,
        name,
        url,
        false
    });

    auto result = persist();

    if (result.isErr()) {
        m_servers.pop_back();
        return result;
    }

    return Ok();
}

geode::Result<> ServerManager::setActiveServer(
    const std::string& id
) {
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
    const std::string& id
) {
    auto it = std::find_if(
        m_servers.begin(),
        m_servers.end(),
        [&](auto const& server) {
            return server.id == id;
        }
    );

    if (it == m_servers.end()) {
        return Err("Server not found");
    }

    if (it->isBuiltin) {
        return Err("Cannot remove the default server");
    }

    if (m_activeServer == id) {
        m_activeServer = "geometrydash";
    }

    ServerProfile removed = *it;
    m_servers.erase(it);

    auto result = persist();

    if (result.isErr()) {
        m_servers.push_back(std::move(removed));
        return result;
    }

    // Profile files are intentionally preserved.
    // This avoids accidental deletion of user data.

    return Ok();
}

geode::Result<> ServerManager::updateServer(
    const std::string& id,
    const std::string& name,
    const std::string& databaseURL
) {
    auto it = std::find_if(
        m_servers.begin(),
        m_servers.end(),
        [&](const auto& server) {
            return server.id == id;
        }
    );

    if (it == m_servers.end()) {
        return geode::Err("Server not found");
    }

    if (it->isBuiltin) {
        return geode::Err("The Geometry Dash server cannot be edited");
    }

    if (name.empty() || databaseURL.empty()) {
        return geode::Err("Name and URL cannot be empty");
    }

    if (
        !databaseURL.starts_with("https://") &&
        !databaseURL.starts_with("http://")
    ) {
        return geode::Err("The URL must use HTTP or HTTPS");
    }

    it->name = name;
    it->databaseURL = databaseURL;

    if (it->databaseURL.back() != '/') {
        it->databaseURL += '/';
    }

    return persist();
}

asp::fs::Path ServerManager::getActiveProfileDirectory() const {
    auto const* server = getActiveServer();

    if (!server || server->isBuiltin) {
        return {};
    }

    return neo::storage::ServerStorage::getProfileDirectory(
        server->id
    );
 }

asp::fs::Path ServerManager::getActiveGameManagerPath() const {
    return neo::storage::ServerStorage::getGameManagerPath(
        m_activeServer
    );
 }

asp::fs::Path ServerManager::getActiveLocalLevelsPath() const {
    return neo::storage::ServerStorage::getLocalLevelsPath(
        m_activeServer
    );
 }
}
