#pragma once

#include <string>

namespace neo::network {

class ServerHttpClient {
public:
    static std::string rewriteURL(
        const std::string& originalURL
    );

    static bool isDatabaseRequest(
        const std::string& url
    );
};

}
