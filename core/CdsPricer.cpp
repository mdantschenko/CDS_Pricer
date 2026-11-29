#include "CdsPricer.hpp"

PricingResult CdsPricer::price(const PricingInput& input) const {
    QuantLib::Settings::instance().evaluationDate() = toDate(input.valuationDate);

    OisCurve oisCurve(input.oisRates);
    CdsCurve cdsCurve(input.cdsSpreads, input.contract.recoveryRate, oisCurve);
    CdsValuation valuation(input.contract, oisCurve, cdsCurve);

    PricingResult result{oisCurve.discountFactors(), cdsCurve.defaultProbabilities(), {}};
    for (const auto& contractSpread : input.contractSpreads)
        result.valuation.push_back(valuation.value(contractSpread));
    return result;
}
