#pragma once
#include "Sensitivities.hpp"

namespace cds {

using namespace QuantLib;

class SampleMarket {
public:
    std::vector<MarketQuote> oisRates() const {
        std::vector<MarketQuote> rates = {{"1M", 0.020}, {"6M", 0.021}, {"1Y", 0.022}, {"2Y", 0.023},
                                          {"5Y", 0.025}, {"10Y", 0.027}, {"20Y", 0.028}};
        return rates;
    }

    std::vector<MarketQuote> cdsSpreads() const {
        std::vector<MarketQuote> spreads = {{"1Y", 0.005}, {"2Y", 0.007}, {"3Y", 0.009},
                                            {"5Y", 0.012}, {"7Y", 0.014}, {"10Y", 0.016}};
        return spreads;
    }

    ContractTerms contractTerms(Protection::Side side) const {
        ContractTerms terms = {.recoveryRate = 0.4, .notional = 1000000.0, .side = side, .upfront = 0.0};
        return terms;
    }

    std::vector<CdsValue> values(const Date& valuationDate, const ContractTerms& terms,
                                 const std::vector<CdsContract>& contracts) const {
        Settings::instance().evaluationDate() = valuationDate;
        CdsDates dates(valuationDate);
        OisCurve oisCurve(oisRates());
        CdsCurve cdsCurve(cdsSpreads(), terms.recoveryRate, oisCurve, dates);
        ext::shared_ptr<PricingEngine> midPointEngine = ext::make_shared<MidPointCdsEngine>(
            cdsCurve.hazardCurve(), terms.recoveryRate, oisCurve.discountCurve());
        ExpectedCashFlows expectedCashFlows(terms, dates, cdsCurve, oisCurve);
        CdsValuation valuation(terms, dates, midPointEngine, expectedCashFlows);
        std::vector<CdsValue> contractValues = valuation.values(contracts);
        return contractValues;
    }

    Sensitivities sensitivities(const Date& valuationDate, const ContractTerms& terms,
                                const std::vector<CdsContract>& contracts) const {
        Settings::instance().evaluationDate() = valuationDate;
        PricingInput input = {.valuationDate = valuationDate,
                              .oisRates = oisRates(),
                              .cdsSpreads = cdsSpreads(),
                              .contractTerms = terms,
                              .contracts = contracts};
        Sensitivities contractSensitivities(input);
        return contractSensitivities;
    }
};

}
