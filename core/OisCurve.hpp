#pragma once
#include "QuantLibConversions.hpp"

class OisCurve {
public:
    explicit OisCurve(const std::vector<MarketQuote>& swapRates);
    QuantLib::Handle<QuantLib::YieldTermStructure> discountCurve() const;
    std::vector<DiscountPoint> discountFactors() const;

private:
    QuantLib::ext::shared_ptr<QuantLib::PiecewiseYieldCurve<QuantLib::Discount, QuantLib::LogLinear>> curve;
};
