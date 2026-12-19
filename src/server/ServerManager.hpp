#pragma once

#include <Geode/Geode.hpp>

#include "ServerProfile.hpp"
#include "../storage/ServerStorage.hpp"

#include <string>
#include <vector>

namespace neo::server {

class ServerManager {
private:
    std::vector<ServerProfile> m_servers;
    std::string m_activeServer;

    ServerManager() = default;

    geode::Result<> persist();

    static std::string createID(
        const std::string& name
    );

public:
    static ServerManager& get();

    void initialize();

    const std::vector<ServerProfile>& getServers() const;

    const ServerProfile* getActiveServer() const;

    const ServerProfile* findServer(
        const std::string& id
    ) const;

    const std::string& getActiveServerID() const;

    // Active profile paths
    asp::fs::Path getActiveGameManagerPath() const;
    asp::fs::Path getActiveLocalLevelsPath() const;

    // Server management
    geode::Result<> addServer(
        const std::string& name,
        const std::string& databaseURL
    );

    geode::Result<> updateServer(
        const std::string& id,
        const std::string& name,
        const std::string& databaseURL
    );

    geode::Result<> setActiveServer(
        const std::string& id
    );

    geode::Result<> removeServer(
        const std::string& id
    );
};

}
