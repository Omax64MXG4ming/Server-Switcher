#pragma once
// ok pagma C+ , why no C- ¯⁠\⁠_⁠(⁠ツ⁠)⁠_⁠/⁠¯
#include <Geode/Geode.hpp>

#include <asp/fs/Path.hpp>
#include "../core/ServerProfile.hpp"
#include <string>
#include <vector>
namespace neo::data {
struct ServerDatabase {
std::vector<neo::core::ServerProfile> servers; // servers servers
std::string activeServer;
};

class ServerStorage {
public: // what, 36% battery, Minecraft
static asp::fs::Path getRoot();
static asp::fs::Path getProfilesDirectory();
static asp::fs::Path getProfileDirectory(const std::string& id);
static asp::fs::Path getGameManagerPath(const std::string& id);
static asp::fs::Path getLocalLevelsPath(const std::string& id);
// geode 🍤
static geode::Result<ServerDatabase> load();
static geode::Result<> save(const ServerDatabase& database);
static geode::Result<> ensureProfile(const std::string& id);
};
}
