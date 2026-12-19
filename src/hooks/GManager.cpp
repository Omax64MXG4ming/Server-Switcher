#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>

#include "../server/ServerManager.hpp"
#include "../storage/ServerStorage.hpp"

using namespace geode::prelude;

class $modify(NeoGDPSwitcherGManager, GManager) {
    void setup() {
        auto const* server =
            neo::server::ServerManager::get().getActiveServer();

        // Geometry Dash keeps its original save files.
        if (!server || server->isBuiltin) {
            GManager::setup();
            return;
        }

        auto profilePath =
            neo::storage::ServerStorage::getProfileDirectory(
                server->id
            );

        // Create the server directory.
        auto directoryResult =
            utils::file::createDirectoryAll(profilePath.string());

        if (!directoryResult) {
            log::error(
                "[NeoGDPSwitcher] Could not create profile directory: {}",
                profilePath.string()
            );

            GManager::setup();
            return;
        }

        // Keep the original filename, but change its directory.
        std::string filename(m_fileName);

        auto fullPath = profilePath / filename;

        m_fileName = fullPath.string();

        log::info(
            "[NeoGDPSwitcher] Using save file: {}",
            fullPath.string()
        );

        GManager::setup();
    }
};
