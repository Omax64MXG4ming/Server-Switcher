#include <Geode/Geode.hpp>
#include <matjson.hpp>

#include "ServerStorage.hpp"
using namespace geode::prelude;

namespace neo::storage {

// Existing path functions...

geode::Result<ServerDatabase> ServerStorage::load() {
    auto path = getRoot() / "servers.json";

    if (!utils::file::exists(path.string())) {
        return Err("Server configuration does not exist");
    }

    auto content = utils::file::readString(path.string());

    if (content.isErr()) {
        return Err(content.unwrapErr());
    }

    auto json = matjson::parse(content.unwrap());

    if (json.isErr()) {
        return Err("Invalid server configuration JSON");
    }

    ServerDatabase database;

    auto const& root = json.unwrap();

    database.activeServer =
        root["activeServer"].asString().unwrapOr("geometrydash");

    auto servers = root["servers"];

    if (!servers.isArray()) {
        return Err("Invalid servers array");
    }

    for (auto const& item : servers) {
        ServerProfile server;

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

    matjson::Value root = matjson::Object();

    root["version"] = 1;
    root["activeServer"] = database.activeServer;

    matjson::Array servers;

    for (auto const& server : database.servers) {
        matjson::Value item = matjson::Object();

        item["id"] = server.id;
        item["name"] = server.name;
        item["databaseURL"] = server.databaseURL;
        item["isBuiltin"] = server.isBuiltin;

        servers.push_back(std::move(item));
    }

    root["servers"] = servers;

    return utils::file::writeString(
        (directory / "servers.json").string(),
        root.dump()
    );
}

}
