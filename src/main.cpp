#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "ui/ServerSwitcherLayer.hpp"

using namespace geode::prelude;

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

$on_mod(Loaded) {
    auto result =
        neo::server::ServerManager::get().initialize();

    if (result.isErr()) {
        log::error(
            "[NeoGDPSwitcher] Initialization failed: {}",
            result.unwrapErr()
        );
    }
}
