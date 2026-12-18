#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>

#include "../server/ServerManager.hpp"

#include <string>

using namespace geode::prelude;

class $modify(NeoGDPSwitcherGManager, GManager) {
    void setup() {
        auto const* server =
            neo::server::ServerManager::get().getActiveServer();

        if (server && !server->isBuiltin) {
            std::string filename(m_fileName);

            auto extension = filename.rfind(".dat");

            if (extension != std::string::npos) {
                auto marker = filename.rfind("-gdps-");

                // Prevent appending the suffix repeatedly.
                if (
                    marker == std::string::npos ||
                    marker > extension
                ) {
                    filename.insert(
                        extension,
                        "-gdps-" + server->id
                    );

                    m_fileName = filename;

                    log::debug(
                        "Server profile file: {}",
                        filename
                    );
                }
            }
        }

        GManager::setup();
    }
};
