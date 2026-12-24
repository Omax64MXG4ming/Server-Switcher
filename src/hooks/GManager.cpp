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

        // Keep Geometry Dash original files.
        if (!server || server->isBuiltin) {
            GManager::setup();
            return;
        }

        // Avoid adding the directory more than once.
        if (!m_fields->m_originalFileName.empty()) {
            GManager::setup();
            return;
        }

        // Preserve the original filename.
        m_fields->m_originalFileName = m_fileName;

        // Ensure the profile directory exists.
        auto result =
            neo::storage::ServerStorage::ensureProfile(server->id);

        if (result.isErr()) {
            log::error(
                "[NeoGDPSwitcher] Failed to create profile: {}",
                result.unwrapErr()
            );

            m_fileName = m_fields->m_originalFileName;
            GManager::setup();
            return;
        }

        // Build a path relative to the game's save directory.
        m_fileName = fmt::format(
            "geode/mods/omarstudios.neo-gdps-switcher/"
            "NeoGDPSwitcher/profiles/{}/{}",
            server->id,
            m_fields->m_originalFileName
        );

        log::info(
            "[NeoGDPSwitcher] Using profile '{}' with file '{}'",
            server->id,
            m_fileName
        );

        GManager::setup();
    }
};
