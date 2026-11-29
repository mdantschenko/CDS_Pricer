#pragma once
#include "PricingJson.hpp"
#include "ServerSettings.hpp"
#include <httplib.h>

namespace cds {

class PricingServer {
    httplib::Server& httpServer;
    PricingJson json;
    std::function<PricingResult(const PricingInput&)> price;
    mutable std::mutex pricingLock;

public:
    PricingServer(httplib::Server& httpServer, const PricingJson& json,
                  std::function<PricingResult(const PricingInput&)> price)
        : httpServer(httpServer), json(json), price(std::move(price)) {}

    void run() {
        httplib::Headers alwaysServeLatestFrontend = {
            {ServerSettings::cacheControlHeader, ServerSettings::revalidateEveryTime}};
        httpServer.set_mount_point(ServerSettings::frontendPath, ServerSettings::frontendDirectory,
                                   alwaysServeLatestFrontend);
        httpServer.Post(ServerSettings::pricingPath,
                        [this](const httplib::Request& request, httplib::Response& response) {
                            answerPricingRequest(request, response);
                        });
        std::cout << "CDS pricer running on http://" << ServerSettings::host << ":" << ServerSettings::port
                  << std::endl;
        httpServer.listen(ServerSettings::host, ServerSettings::port);
    }

private:
    void answerPricingRequest(const httplib::Request& request, httplib::Response& response) const {
        std::lock_guard<std::mutex> oneRequestAtATimeBecauseEvaluationDateIsGlobal(pricingLock);
        try {
            PricingResult result = price(json.readInput(request.body));
            response.set_content(json.writeResult(result), ServerSettings::jsonContentType);
        } catch (const std::exception& error) {
            response.status = httplib::StatusCode::BadRequest_400;
            response.set_content(json.writeError(error), ServerSettings::jsonContentType);
        }
    }
};

}
