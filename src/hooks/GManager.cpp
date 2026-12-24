#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>

#include "../server/ServerManager.hpp"
#include "../storage/ServerStorage.hpp"

using namespace geode::prelude;

class $modify(NeoGDPSwitcherGManager, GManager) {

    struct Fields {
        std::string m_originalFileName;
    };

    void setup() {
        auto const* server =
            neo::server::ServerManager::get().getActiveServer();

        // Geometry Dash uses its original save files.
        if (!server || server->isBuiltin) {
            GManager::setup();
            return;
        }

        // Prevent adding the profile directory more than once.
        if (!m_fields->m_originalFileName.empty()) {
            GManager::setup();
            return;
        }

        // Preserve the original filename.
        m_fields->m_originalFileName = m_fileName;

        auto profilePath =
            neo::storage::ServerStorage::getProfileDirectory(
                server->id
            );

        auto directoryResult =
            utils::file::createDirectoryAll(profilePath.string());

        if (directoryResult.isErr()) {
            log::error(
                "[NeoGDPSwitcher] Failed to create profile directory: {}",
                directoryResult.unwrapErr()
            );

            m_fileName = m_fields->m_originalFileName;
            GManager::setup();
            return;
        }

        // Use a path relative to the game's save directory.
        auto relativePath =
            dirs::getSaveDir().relativeTo(profilePath);

        // The profile directory is inside the mod save directory.
        // Construct the filename from its relative location.
        auto saveDirectory = dirs::getSaveDir();

        auto relativeProfile =
            profilePath.lexicallyRelative(saveDirectory);

        if (relativeProfile.empty()) {
            log::error(
                "[NeoGDPSwitcher] Could not calculate relative profile path"
            );

            m_fileName = m_fields->m_originalFileName;
            GManager::setup();
            return;
        }

        m_fileName = (
            relativeProfile / m_fields->m_originalFileName
        ).string();

        log::info(
            "[NeoGDPSwitcher] Profile save: {}",
            m_fileName
        );

        GManager::setup();
    }
};
