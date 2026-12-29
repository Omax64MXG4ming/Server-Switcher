#pragma once 
// string strig 
#include <string>
namespace neo::network {
class HttpInterceptor {
public:
static bool isDatabaseRequest(const std::string& url);
static std::string rewriteURL(const std::string& originalURL);
}; // ok, no space 🌌 
}
