#pragma once
#include "CdsCurve.hpp"

class CdsValuation {
public:
    CdsValuation(const ContractTerms& contract, const OisCurve& oisCurve, const CdsCurve& cdsCurve);
    CdsValue value(const MarketQuote& contractSpread) const;

private:
    ContractTerms contract;
    const CdsCurve& cdsCurve;
    QuantLib::ext::shared_ptr<QuantLib::PricingEngine> engine;
};
