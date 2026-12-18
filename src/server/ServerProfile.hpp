#pragma once

#include <string>

namespace neo::server {

struct ServerProfile {
    std::string id;
    std::string name;
    std::string databaseURL;

    bool isBuiltin = false;
};

}
