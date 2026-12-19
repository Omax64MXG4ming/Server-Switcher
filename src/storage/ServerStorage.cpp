#include "ServerStorage.hpp"

#include <Geode/Geode.hpp>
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

}
