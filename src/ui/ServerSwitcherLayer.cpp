#include "ServerSwitcherLayer.hpp"
#include <Geode/Geode.hpp>
using namespace geode::prelude;
ServerSwitcherLayer* ServerSwitcherLayer::create() {
  auto ret = new ServerSwitcherLayer();
  if (ret && ret->init()) {
    ret->autorelease();
    return ret;
  }
  CC_SAFE_DELETE(ret);
  return nullptr;
}

bool ServerSwitcherLayer::init() {
  if (!Popup::init(360.f, 280.f)) {
    return false;
  }
  
  setTitle("Servers Switcher");
  auto size = m_mainLayer->getContentSize();
  auto description = CCLabelBMFont::create(
  "Manage your Game servers",
  "chatFont.fnt");
  description->setScale(0.55f);
  description->setPosition({size.width / 2.f, size.height - 38.f});
  m_mainLayer->addChild(description);
  m_selectedServer.clear();
  m_nameInput = TextInput::create(300.f, "Server Name");
  m_nameInput->setPosition({size.width / 2.f, 105.f});
  m_mainLayer->addChild(m_nameInput);
  m_urlInput = TextInput::create(300.f, "Database URL");
  m_urlInput->setPosition({size.width / 2.f, 70.f});
  m_mainLayer->addChild(m_urlInput);
  
  auto menu = CCMenu::create();
  menu->setPosition({ 0.f, 0.f });
  
  auto addButton = CCMenuItemSpriteExtra::create(
  ButtonSprite::create(
  "Add",
  "bigFont.fnt",
  "GJ_button_01.png",
  0.6f),
  this,
  menu_selector(ServerSwitcherLayer::onAddServer));
  addButton->setPosition({size.width / 2.f - 115.f, 29.f});
  menu->addChild(addButton);
  
  auto saveButton = CCMenuItemSpriteExtra::create(
  ButtonSprite::create(
  "Save",
  "bigFont.fnt",
  "GJ_button_05.png",
  0.6f),
  this,
  menu_selector(ServerSwitcherLayer::onSaveServer));
  
  saveButton->setPosition({size.width / 2.f, 29.f});
  menu->addChild(saveButton);
  
  auto deleteButton = CCMenuItemSpriteExtra::create(
  ButtonSprite::create(
  "Delete",
  "bigFont.fnt",
  "GJ_button_06.png",
  0.6f),
  this,
  menu_selector(ServerSwitcherLayer::onDeleteServer));

  deleteButton->setPosition({size.width / 2.f + 115.f, 29.f});
  menu->addChild(deleteButton);
  m_mainLayer->addChild(menu);
  m_switchMenu = CCMenu::create();
  m_switchMenu->setPosition({ 0.f, 0.f });

  auto switchButton = CCMenuItemSpriteExtra::create(
  ButtonSprite::create(
  "Use Selected Server + Restart",
  "bigFont.fnt",
  "GJ_button_02.png",
  0.55f),
  this,
  menu_selector(ServerSwitcherLayer::onSwitchServer));
  
  switchButton->setID("switch-server-button"_spr);
  switchButton->setPosition({size.width / 2.f, -5.f});

  m_switchMenu->addChild(switchButton);
  m_mainLayer->addChild(m_switchMenu);
  
  refreshServers();
  updateSwitchButton();
  return true;
}

void ServerSwitcherLayer::refreshServers() {
  if (m_serverMenu) {
    m_serverMenu->removeFromParent();
    m_serverMenu = nullptr;
  }
  
  auto& manager = neo::core::ServerManager::get();
  m_serverMenu = CCMenu::create();
  m_serverMenu->setPosition({ 0.f, 0.f });
  const auto& servers = manager.getServers();
  int index = 0;
  for (const auto& server : servers) {
    std::string label = server.name;
    if (server.id == m_selectedServer) {
      label = "> " + label;
    } if (server.id == manager.getActiveServerID()) {
      label = "[ACTIVE] " + label;
    }
    
    auto button = CCMenuItemSpriteExtra::create(
    ButtonSprite::create(
    label.c_str(),
    "bigFont.fnt",
    "GJ_button_04.png",
    0.55f),
    this,
    menu_selector(ServerSwitcherLayer::onSelectServer));

    button->setTag(index);
    button->setPosition({180.f, 190.f - (index * 27.f)});
    m_serverMenu->addChild(button);
    ++index;
  } if (servers.empty()) {
    auto emptyLabel = CCLabelBMFont::create(
    "No servers available",
    "chatFont.fnt");
    emptyLabel->setScale(0.65f);
    emptyLabel->setPosition({180.f, 190.f});
    m_serverMenu->addChild(emptyLabel);
  }
  m_mainLayer->addChild(m_serverMenu);
}

void ServerSwitcherLayer::onSelectServer(CCObject* sender) {
  auto button = static_cast<CCNode*>(sender);
  int index = button->getTag();
  const auto& servers = neo::core::ServerManager::get().getServers();
  
  if (index < 0 || index >= static_cast<int>(servers.size())) {
    return;
  }
  selectServer(servers[index].id);
}

void ServerSwitcherLayer::selectServer(const std::string& id) {
  if (m_selectedServer == id) {
    clearSelectedServer();
    refreshServers();
    return;
  }
  m_selectedServer = id;
  loadSelectedServer();
  refreshServers();
  updateSwitchButton();
}

void ServerSwitcherLayer::clearSelectedServer() {
  m_selectedServer.clear();
  if (m_nameInput) {
  m_nameInput->setString("");
  } if (m_urlInput) {
    m_urlInput->setString("");
  }
  updateSwitchButton();
}

void ServerSwitcherLayer::updateSwitchButton() {
  if (!m_switchMenu) {
    return;
  }
  const auto& manager = neo::core::ServerManager::get();
  bool shouldShow =
  !m_selectedServer.empty() &&
  m_selectedServer != manager.getActiveServerID();
  m_switchMenu->setVisible(shouldShow);
}

void ServerSwitcherLayer::loadSelectedServer() {
  auto server = neo::core::ServerManager::get().findServer(m_selectedServer);
  if (!server) {
    clearSelectedServer();
    return;
  }
  m_nameInput->setString(server->name);
  m_urlInput->setString(server->databaseURL);
  updateSwitchButton();
}

void ServerSwitcherLayer::onAddServer(CCObject*) {
  auto result = neo::core::ServerManager::get().addServer(
  m_nameInput->getString(),
  m_urlInput->getString());
  
  if (result.isErr()) {
    FLAlertLayer::create(
      "Servers Switcher",
      result.unwrapErr().c_str(),
      "OK")->show();
    return;
  }
  
  const auto& servers = neo::core::ServerManager::get().getServers();
  if (!servers.empty()) {
    m_selectedServer = servers.back().id;
  }
  loadSelectedServer();
  refreshServers();
  
  FLAlertLayer::create(
        "Server Added",
        "The server profile was created successfully.",
        "OK"
    )->show();
}

void ServerSwitcherLayer::onSaveServer(CCObject*) {
    if (m_selectedServer.empty()) {
        FLAlertLayer::create(
            "Neo GDPS Switcher",
            "Select a server before editing it.",
            "OK"
        )->show();

        return;
    }
  
  auto result = neo::core::ServerManager::get().updateServer(
  m_selectedServer,
  m_nameInput->getString(),
  m_urlInput->getString());

  if (result.isErr()) {
    FLAlertLayer::create(
      "Save Failed",
      result.unwrapErr().c_str(),
      "OK")->show();
    return;
  }
  loadSelectedServer();
  refreshServers();
  
  FLAlertLayer::create(
    "Server Updated",
    "The server profile has been saved.",
    "OK")->show();
}

void ServerSwitcherLayer::onDeleteServer(CCObject*) {
if (m_selectedServer.empty()) {
  FLAlertLayer::create(
    "Neo GDPS Switcher",
    "Select a server first.",
    "OK")->show();
  return;
}
  auto result = neo::core::ServerManager::get().removeServer(
  m_selectedServer);
  
  if (result.isErr()) {
        FLAlertLayer::create(
          "Delete Failed",
          result.unwrapErr().c_str(),
          "OK")->show();

        return;
    }

    clearSelectedServer();
    refreshServers();

    FLAlertLayer::create(
        "Server Deleted",
        "The server was removed from the list. Its saved profile data is preserved.",
        "OK"
    )->show();
}

void ServerSwitcherLayer::onSwitchServer(CCObject*) {
    if (m_selectedServer.empty()) {
        return;
    }

    auto& manager =
        neo::core::ServerManager::get();

    if (m_selectedServer == manager.getActiveServerID()) {
        updateSwitchButton();
        return;
    }

    auto selectedID = m_selectedServer;

    createQuickPopup(
        "Change Server",
        "Geometry Dash must restart to load the selected server profile. Continue?",
        "Cancel",
        "Restart",
        [selectedID](auto, bool confirmed) {
            if (!confirmed) {
                return;
            }

            auto result =
                neo::core::ServerManager::get().setActiveServer(
                    selectedID
                );

            if (result.isErr()) {
                FLAlertLayer::create(
                    "Switch Failed",
                    result.unwrapErr().c_str(),
                    "OK"
                )->show();

                return;
            }

            log::info(
                "[NeoGDPSwitcher] Switching to server: {}",
                selectedID
            );

            utils::game::restart(true);
        }
    );
} // welp, get ui, why spacd?
