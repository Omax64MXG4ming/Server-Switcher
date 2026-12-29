#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "core/ServerManager.hpp"
#include "ui/ServerSwitcherLayer.hpp"

using namespace geode::prelude;
$on_mod(Loaded) {
  neo::core::ServerManager::get().initialize();
}

class $modify(NeoGDPSwitcherMenuLayer, MenuLayer) {
bool init() {
  if (!MenuLayer::init()) {
    return false;
  }
  auto bottomMenu = getChildByID("bottom-menu");
  if (!bottomMenu) {
    log::warn("[NeoGDPSwitcher] bottom-menu not found");
    return true;
  }
  auto sprite = CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png");
  auto button = CCMenuItemSpriteExtra::create(
  sprite,
  this,
  menu_selector(NeoGDPSwitcherMenuLayer::onOpenSwitcher));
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
