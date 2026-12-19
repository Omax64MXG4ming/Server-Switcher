#include "ServerStorage.hpp"

using namespace geode::prelude;

namespace neo::storage {

asp::fs::Path ServerStorage::getRoot() {
    return Mod::get()->getSaveDir() / "NeoGDPSwitcher";
}

asp::fs::Path ServerStorage::getProfilesDirectory() {
    return getRoot() / "profiles";
}

asp::fs::Path ServerStorage::getProfileDirectory(
    const std::string& id
) {
    return getProfilesDirectory() / id;
}

asp::fs::Path ServerStorage::getGameManagerPath(
    const std::string& id
) {
    return getProfileDirectory(id) / "CCGameManager.dat";
}

asp::fs::Path ServerStorage::getLocalLevelsPath(
    const std::string& id
) {
    return getProfileDirectory(id) / "CCLocalLevels.dat";
}

}
