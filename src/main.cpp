#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "server/ServerManager.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    neo::server::ServerManager::get().initialize();

    log::info("Neo GDPS Switcher initialized!");
}

class $modify(
    NeoGDPSMenuLayer,
    MenuLayer
) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("bottom-menu");

        if (!menu) {
            log::warn("Could not find bottom-menu");
            return true;
        }

        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_likeBtn_001.png"
        );

        if (!sprite) {
            log::warn("Could not create switcher button sprite");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(
                NeoGDPSMenuLayer::onNeoGDPSSwitcher
            )
        );

        if (!button) {
            return true;
        }

        button->setID("neo-gdps-switcher-button"_spr);

        menu->addChild(button);
        menu->updateLayout();

        return true;
    }

    void onNeoGDPSSwitcher(CCObject*) {
        auto& manager =
            neo::server::ServerManager::get();

        std::string message;

        message += "Saved server profiles:\n\n";

        for (auto const& server : manager.getServers()) {
            message += server.name;

            if (server.id == manager.getActiveServerID()) {
                message += "  <cg>[ACTIVE]</c>";
            }

            message += "\n";
            message += server.databaseURL;
            message += "\n\n";
        }

        FLAlertLayer::create(
            "Neo GDPS Switcher",
            message,
            "OK"
        )->show();
    }
};
