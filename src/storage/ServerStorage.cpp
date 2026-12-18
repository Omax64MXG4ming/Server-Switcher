#include "ServerStorage.hpp"

#include <Geode/utils/file.hpp>
#include <matjson.hpp>

#include <algorithm>
#include <cctype>

using namespace geode::prelude;

namespace neo::storage {

static bool isSafeID(const std::string& id) {
    if (id.empty() || id.size() > 64) {
        return false;
    }

    return std::all_of(
        id.begin(),
        id.end(),
        [](unsigned char c) {
            return std::isalnum(c) ||
                   c == '-' ||
                   c == '_';
        }
    );
}

asp::fs::Path ServerStorage::getRoot() {
    return Mod::get()->getSaveDir() /
        "NeoGDPSwitcher";
}

asp::fs::Path ServerStorage::getProfilesDirectory() {
    return getRoot() / "profiles";
}

asp::fs::Path ServerStorage::getProfileDirectory(
    const std::string& id
) {
    if (!isSafeID(id)) {
        return getProfilesDirectory() / "invalid";
    }

    return getProfilesDirectory() / id;
}

geode::Result<> ServerStorage::ensureProfile(
    const std::string& id
) {
    if (!isSafeID(id)) {
        return Err("Invalid server profile ID");
    }

    auto result = utils::file::createDirectoryAll(
        getProfileDirectory(id)
    );

    if (result.isErr()) {
        return Err(
            "Cannot create profile directory: {}",
            result.unwrapErr()
        );
    }

    return Ok();
}

geode::Result<ServerDatabase> ServerStorage::load() {
    auto path = getRoot() / "servers.json";

    auto contents = utils::file::readString(path);

    if (contents.isErr()) {
        return Err(
            "Cannot read servers.json: {}",
            contents.unwrapErr()
        );
    }

    auto parsed = matjson::parse(contents.unwrap());

    if (parsed.isErr()) {
        return Err(
            "Invalid servers.json: {}",
            parsed.unwrapErr().message
        );
    }

    auto json = std::move(parsed).unwrap();

    auto serversResult = json["servers"].asArray();

    if (serversResult.isErr()) {
        return Err("Missing servers array");
    }

    ServerDatabase database;

    for (auto const& item : serversResult.unwrap()) {
        auto id = item["id"].asString();
        auto name = item["name"].asString();
        auto url = item["url"].asString();

        if (id.isErr() || name.isErr() || url.isErr()) {
            continue;
        }

        auto serverID = id.unwrap();

        if (!isSafeID(serverID)) {
            continue;
        }

        database.servers.push_back({
            serverID,
            name.unwrap(),
            url.unwrap(),
            serverID == "geometrydash"
        });
    }

    auto active = json["activeServer"].asString();

    if (active.isOk()) {
        database.activeServer = active.unwrap();
    }

    if (database.servers.empty()) {
        return Err("No valid server profiles found");
    }

    auto activeExists = std::find_if(
        database.servers.begin(),
        database.servers.end(),
        [&](auto const& server) {
            return server.id == database.activeServer;
        }
    );

    if (activeExists == database.servers.end()) {
        database.activeServer = database.servers.front().id;
    }

    return Ok(std::move(database));
}

geode::Result<> ServerStorage::save(
    const ServerDatabase& database
) {
    auto createResult = utils::file::createDirectoryAll(
        getRoot()
    );

    if (createResult.isErr()) {
        return Err(
            "Cannot create storage directory: {}",
            createResult.unwrapErr()
        );
    }

    matjson::Value servers = matjson::Value::array();

    for (auto const& server : database.servers) {
        if (!isSafeID(server.id)) {
            return Err("Invalid profile ID: {}", server.id);
        }

        servers.asArray().unwrap().push_back(
            matjson::makeObject({
                { "id", server.id },
                { "name", server.name },
                { "url", server.databaseURL }
            })
        );
    }

    auto json = matjson::makeObject({
        { "version", 1 },
        { "activeServer", database.activeServer },
        { "servers", std::move(servers) }
    });

    auto result = utils::file::writeString(
        getRoot() / "servers.json",
        json.dump(4)
    );

    if (result.isErr()) {
        return Err(
            "Cannot save servers.json: {}",
            result.unwrapErr()
        );
    }

    return Ok();
}

}
