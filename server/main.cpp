#include "PricingServer.hpp"
#include "Sensitivities.hpp"

using namespace cds;

PricingResult price(const PricingInput& input) {
    Settings::instance().evaluationDate() = input.valuationDate;
    CdsDates dates(input.valuationDate);

    OisCurve oisCurve(input.oisRates);
    CdsCurve cdsCurve(input.cdsSpreads, input.contractTerms.recoveryRate, oisCurve, dates);
    ext::shared_ptr<PricingEngine> midPointEngine = ext::make_shared<MidPointCdsEngine>(
        cdsCurve.hazardCurve(), input.contractTerms.recoveryRate, oisCurve.discountCurve());
    ExpectedCashFlows expectedCashFlows(input.contractTerms, dates, cdsCurve, oisCurve);
    CdsValuation valuation(input.contractTerms, dates, midPointEngine, expectedCashFlows);
    Sensitivities sensitivities(input);

    PricingResult result = {.oisCurve = oisCurve.discountFactors(),
                            .cdsCurve = cdsCurve.defaultProbabilities(),
                            .valuation = valuation.values(input.contracts),
                            .cs01 = sensitivities.cs01(),
                            .ir01 = sensitivities.ir01()};
    return result;
}

int main() {
    httplib::Server httpServer;
    PricingJson json;
    PricingServer server(httpServer, json, price);
    server.run();
}
