#pragma once
#include <string>
namespace neo::core {
struct ServerProfile {
std::string id;
std::string name;
std::string databaseURL;
bool isBuiltin = false;
};
}
