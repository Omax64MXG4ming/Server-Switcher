#include "ServerHttpClient.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>

#include "../server/ServerManager.hpp"

#include <array>

using namespace geode::prelude;

namespace neo::network {

static constexpr std::array<const char*, 4> DATABASE_PREFIXES = {
    "https://www.boomlings.com/database/",
    "http://www.boomlings.com/database/",
    "https://boomlings.com/database/",
    "http://boomlings.com/database/"
};

bool ServerHttpClient::isDatabaseRequest(
    const std::string& url
) {
    for (auto prefix : DATABASE_PREFIXES) {
        if (url.starts_with(prefix)) {
            return true;
        }
    }

    return false;
}

std::string ServerHttpClient::rewriteURL(
    const std::string& originalURL
) {
    auto const* server =
        neo::server::ServerManager::get().getActiveServer();

    if (!server || server->isBuiltin) {
        return originalURL;
    }

    for (auto prefix : DATABASE_PREFIXES) {
        const std::string base(prefix);

        if (originalURL.starts_with(base)) {
            auto endpoint = originalURL.substr(
                base.size()
            );

            return server->databaseURL + endpoint;
        }
    }

    return originalURL;
}

}

// HTTP interception

void neoServerSwitcherSend(
    cocos2d::extension::CCHttpClient* self,
    cocos2d::extension::CCHttpRequest* request
) {
    if (!request) {
        self->send(request);
        return;
    }

    const std::string originalURL = request->getUrl();

    const std::string newURL =
        neo::network::ServerHttpClient::rewriteURL(
            originalURL
        );

    if (newURL != originalURL) {
        log::info(
            "[ServerSwitcher] {} -> {}",
            originalURL,
            newURL
        );

        request->setUrl(newURL.c_str());
    }

    self->send(request);
}

$execute {
    auto result = Mod::get()->hook(
        reinterpret_cast<void*>(
            geode::addresser::getNonVirtual(
                geode::modifier::Resolve<
                    cocos2d::extension::CCHttpRequest*
                >::func(
                    &cocos2d::extension::CCHttpClient::send
                )
            )
        ),
        &neoServerSwitcherSend,
        "cocos2d::extension::CCHttpClient::send",
        tulip::hook::TulipConvention::Thiscall
    );

    if (result.isErr()) {
        log::error(
            "[ServerSwitcher] HTTP hook failed: {}",
            result.unwrapErr()
        );
    }
    else {
        log::info(
            "[ServerSwitcher] HTTP hook installed"
        );
    }
}
