#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>
// function, umm, sabe data of the servers "> Geometry Dash"
#include "../../core/ServerManager.hpp"
#include "../../data/ServerStorage.hpp"

using namespace geode::prelude;
class $modify(NeoGDPSwitcherGManager, GManager) {
struct Fields {
std::string originalFileName;
};

void setup() {
  auto const* server = neo::core::ServerManager::get().getActiveServer();
  if (!server || server->isBuiltin) {
    GManager::setup();
    return;
  } if (!m_fields->originalFileName.empty()) {
    GManager::setup();
    return;
  }
  
  m_fields->originalFileName = m_fileName;
  auto result = neo::data::ServerStorage::ensureProfile(server->id);
  if (result.isErr()) {
    log::error("[NeoGDPSwitcher] Failed to create profile: {}",
      result.unwrapErr());
    m_fileName = m_fields->originalFileName;
    GManager::setup();
    return;
  }
  m_fileName = fmt::format(
    "geode/mods/omarstudios.gdps-switcher/"
    "NeoGDPSwitcher/profiles/{}/{}",
    server->id,
    m_fields->originalFileName);
    log::info("[NeoGDPSwitcher] Using profile '{}' with file '{}'",
      server->id,
      m_fileName);
  GManager::setup();
}
};
