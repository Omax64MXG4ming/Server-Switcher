#pragma once

#include <Geode/Geode.hpp>
#include <asp/fs/Path.hpp>

#include "../server/ServerProfile.hpp"

#include <string>
#include <vector>

namespace neo::storage {

struct ServerDatabase {
    std::vector<neo::server::ServerProfile> servers;
    std::string activeServer;
};

class ServerStorage {
public:
    static asp::fs::Path getRoot();
    static asp::fs::Path getProfilesDirectory();

    static asp::fs::Path getProfileDirectory(
        const std::string& id
    );

    static asp::fs::Path getGameManagerPath(
        const std::string& id
    );

    static asp::fs::Path getLocalLevelsPath(
        const std::string& id
    );

    static geode::Result<ServerDatabase> load();
    static geode::Result<> save(
        const ServerDatabase& database
    );

    static geode::Result<> ensureProfile(
        const std::string& id
    );
};

}
