#pragma once
#include <string>

namespace cds {

struct ServerSettings {
    static inline const std::string host = "localhost";
    static constexpr int port = 8080;
    static inline const std::string frontendPath = "/";
    static inline const std::string frontendDirectory = FRONTEND_DIRECTORY;
    static inline const std::string pricingPath = "/api/price";
    static inline const std::string jsonContentType = "application/json";
    static inline const std::string cacheControlHeader = "Cache-Control";
    static inline const std::string revalidateEveryTime = "no-cache";
};

}
