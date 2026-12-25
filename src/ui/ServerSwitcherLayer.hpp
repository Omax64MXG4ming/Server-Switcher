#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

#include "../server/ServerManager.hpp"

using namespace geode::prelude;

class ServerSwitcherLayer : public Popup {
protected:
    TextInput* m_nameInput = nullptr;
    TextInput* m_urlInput = nullptr;

    CCMenu* m_serverMenu = nullptr;
    CCMenu* m_switchMenu = nullptr;
    std::string m_selectedServer;

    bool init() override;

    void refreshServers();
    void selectServer(const std::string& id);
    void loadSelectedServer();
void clearSelectedServer();
void updateSwitchButton();
    void onSelectServer(CCObject* sender);
    void onAddServer(CCObject*);
    void onSaveServer(CCObject*);
    void onDeleteServer(CCObject*);
    void onSwitchServer(CCObject*);

public:
    static ServerSwitcherLayer* create();
};
