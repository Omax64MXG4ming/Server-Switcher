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
    // Root directory owned by this mod.
    static asp::fs::Path getRoot();

    // Server profiles directory.
    static asp::fs::Path getProfilesDirectory();

    // Individual server directory.
    static asp::fs::Path getProfileDirectory(
        const std::string& id
    );

    // Configuration.
    static geode::Result<ServerDatabase> load();

    static geode::Result<> save(
        const ServerDatabase& database
    );

    // Create an individual profile directory.
    static geode::Result<> ensureProfile(
        const std::string& id
    );
}

}
