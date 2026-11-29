#include "PricingServer.hpp"
#include <httplib.h>
#include <nlohmann/json.hpp>

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MarketQuote, tenor, value)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ContractTerms, recoveryRate, notional, side, upfront)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PricingInput, valuationDate, oisRates, cdsSpreads, contract, contractSpreads)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(DiscountPoint, date, discountFactor)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(DefaultProbabilityPoint, date, survivalProbability, defaultProbability,
                                   defaultProbabilitySincePreviousDate)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CdsValue, tenor, contractSpread, marketValue, premiumLeg, protectionLeg, check,
                                   fairSpread, fairUpfront)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PricingResult, oisCurve, cdsCurve, valuation)

PricingServer::PricingServer(const CdsPricer& pricer) : pricer(pricer) {}

void PricingServer::run(int port) const {
    httplib::Server server;
    server.set_mount_point("/", FRONTEND_DIRECTORY);
    server.Post("/api/price", [this](const httplib::Request& request, httplib::Response& response) {
        try {
            PricingResult result = pricer.price(nlohmann::json::parse(request.body).get<PricingInput>());
            response.set_content(nlohmann::json(result).dump(), "application/json");
        } catch (const std::exception& error) {
            response.status = 400;
            response.set_content(nlohmann::json{{"error", error.what()}}.dump(), "application/json");
        }
    });
    std::cout << "CDS pricer running on http://localhost:" << port << std::endl;
    server.listen("localhost", port);
}
