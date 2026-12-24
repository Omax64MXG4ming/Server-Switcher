#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "ui/ServerSwitcherLayer.hpp"
#include "server/ServerManager.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("[NeoGDPSwitcher] Loading server configuration...");

    neo::server::ServerManager::get().initialize();

    log::info(
        "[NeoGDPSwitcher] Loaded active server: {}",
        neo::server::ServerManager::get().getActiveServerID()
    );
}

// Initialize server configuration when the mod loads.
$on_mod(Loaded) {
    neo::server::ServerManager::get().initialize();
}

class $modify(NeoGDPSwitcherMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto bottomMenu = this->getChildByID("bottom-menu");

        if (!bottomMenu) {
            log::warn("[NeoGDPSwitcher] bottom-menu not found");
            return true;
        }

        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_likeBtn_001.png"
        );

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(NeoGDPSwitcherMenuLayer::onOpenSwitcher)
        );

        button->setID("neo-gdps-switcher-button"_spr);

        bottomMenu->addChild(button);
        bottomMenu->updateLayout();

        return true;
    }

    void onOpenSwitcher(CCObject*) {
        auto popup = ServerSwitcherLayer::create();

        if (popup) {
            popup->show();
        }
    }
};
