#pragma once
#include <cstdlib>
#include <string>

namespace cds {

inline std::string environmentValue(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return value != nullptr ? value : fallback;
}

struct ServerSettings {
    static inline const std::string host = environmentValue("SERVER_HOST", "localhost");
    static inline const int port = std::stoi(environmentValue("SERVER_PORT", "8080"));
    static inline const std::string frontendPath = "/";
    static inline const std::string frontendDirectory = FRONTEND_DIRECTORY;
    static inline const std::string pricingPath = "/api/price";
    static inline const std::string jsonContentType = "application/json";
    static inline const std::string cacheControlHeader = "Cache-Control";
    static inline const std::string revalidateEveryTime = "no-cache";
};

}
