#include "ServerStorage.hpp"

#include <Geode/Geode.hpp>
#include <matjson.hpp>

#include "../server/ServerProfile.hpp"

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

// Load server configuration
geode::Result<ServerDatabase> ServerStorage::load() {
    auto path = getRoot() / "servers.json";

    // readString returns an error if the file doesn't exist.
    auto content = utils::file::readString(path.string());

    if (content.isErr()) {
        return Err(content.unwrapErr());
    }

    auto parsed = matjson::parse(content.unwrap());

    if (parsed.isErr()) {
        return Err("Invalid server configuration JSON");
    }

    auto root = std::move(parsed).unwrap();

    if (!root.isObject()) {
        return Err("Invalid server configuration");
    }

    ServerDatabase database;

    database.activeServer =
        root["activeServer"].asString()
            .unwrapOr("geometrydash");

    auto const& servers = root["servers"];

    if (!servers.isArray()) {
        return Err("Invalid servers array");
    }

    for (auto const& item : servers) {
        if (!item.isObject()) {
            continue;
        }

        neo::server::ServerProfile server;

        server.id =
            item["id"].asString().unwrapOr("");

        server.name =
            item["name"].asString().unwrapOr("");

        server.databaseURL =
            item["databaseURL"].asString().unwrapOr("");

        server.isBuiltin =
            item["isBuiltin"].asBool().unwrapOr(false);

        if (!server.id.empty()) {
            database.servers.push_back(std::move(server));
        }
    }

    return Ok(std::move(database));
}

// Save server configuration
geode::Result<> ServerStorage::save(
    const ServerDatabase& database
) {
    auto directory = getRoot();

    auto create = utils::file::createDirectoryAll(
        directory.string()
    );

    if (create.isErr()) {
        return Err(create.unwrapErr());
    }

    matjson::Value root = matjson::Value::object();

    root["version"] = 1;
    root["activeServer"] = database.activeServer;

    matjson::Value servers = matjson::Value::array();

    for (auto const& server : database.servers) {
        matjson::Value item = matjson::Value::object();

        item["id"] = server.id;
        item["name"] = server.name;
        item["databaseURL"] = server.databaseURL;
        item["isBuiltin"] = server.isBuiltin;

        servers.push(std::move(item));
    }

    root["servers"] = std::move(servers);

    return utils::file::writeString(
        (directory / "servers.json").string(),
        root.dump()
    );
}

// Create server profile directory
geode::Result<> ServerStorage::ensureProfile(
    const std::string& id
) {
    auto directory = getProfileDirectory(id);

    return utils::file::createDirectoryAll(
        directory.string()
    );
}

}
