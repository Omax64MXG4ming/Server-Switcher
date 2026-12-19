#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>

#include "../server/ServerManager.hpp"

#include <string>

using namespace geode::prelude;

class $modify(NeoGDPSwitcherGManager, GManager) {
public:
    void setup() {
        auto const* server =
            neo::server::ServerManager::get().getActiveServer();

        // Keep original Geometry Dash save filenames.
        if (!server || server->isBuiltin) {
            GManager::setup();
            return;
        }

        std::string filename(m_fileName);

        // Find the .dat extension.
        auto extension = filename.rfind(".dat");

        if (extension == std::string::npos) {
            GManager::setup();
            return;
        }

        // Remove an existing server suffix, if present.
        auto marker = filename.rfind("-gdps-");

        if (marker != std::string::npos && marker < extension) {
            filename.erase(marker, extension - marker);
            extension = filename.rfind(".dat");
        }

        // Add the active server identifier.
        filename.insert(
            extension,
            "-gdps-" + server->id
        );

        // Apply the modified filename before loading.
        m_fileName = filename;

        log::debug(
            "[NeoGDPSwitcher] Save file: {}",
            filename
        );

        GManager::setup();
    }
};
