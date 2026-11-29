#include "CdsCurve.hpp"
#include "CdsValuation.hpp"
#include "PricingServer.hpp"

using namespace cds;

PricingResult price(const PricingInput& input) {
    Settings::instance().evaluationDate() = input.valuationDate;
    CdsDates dates(input.valuationDate);

    OisCurve oisCurve(input.oisRates);
    CdsCurve cdsCurve(input.cdsSpreads, input.contractTerms.recoveryRate, oisCurve, dates);
    ext::shared_ptr<PricingEngine> midPointEngine = ext::make_shared<MidPointCdsEngine>(
        cdsCurve.hazardCurve(), input.contractTerms.recoveryRate, oisCurve.discountCurve());
    CdsValuation valuation(input.contractTerms, dates, midPointEngine);

    PricingResult result = {.oisCurve = oisCurve.discountFactors(),
                            .cdsCurve = cdsCurve.defaultProbabilities(),
                            .valuation = valuation.values(input.contracts)};
    return result;
}

int main() {
    httplib::Server httpServer;
    PricingJson json;
    PricingServer server(httpServer, json, price);
    server.run();
}
