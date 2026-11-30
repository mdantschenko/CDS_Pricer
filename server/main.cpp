#include "PricingServer.hpp"
#include "Sensitivities.hpp"

using namespace cds;

PricingResult price(const PricingInput& input) {
    Settings::instance().evaluationDate() = input.valuationDate;
    CdsDates dates(input.valuationDate);

    OisCurve oisCurve(input.oisRates, dates.curveReferenceDate());
    CdsCurve cdsCurve(input.cdsSpreads, input.contractTerms.recoveryRate, oisCurve, dates);
    ExpectedCashFlows expectedCashFlows(input.contractTerms, cdsCurve, oisCurve);
    CdsValuation valuation(input.contractTerms, dates, cdsCurve.pricingEngine(), expectedCashFlows);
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
