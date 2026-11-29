#pragma once
#include "MarketConventions.hpp"
#include "PricingData.hpp"

namespace cds {

using namespace QuantLib;

class OisCurve {
    using OisDiscountCurve = PiecewiseYieldCurve<Discount, LogLinear>;

    ext::shared_ptr<OvernightIndex> estr;
    ext::shared_ptr<OisDiscountCurve> curve;

public:
    explicit OisCurve(const std::vector<MarketQuote>& swapRates)
        : estr(estrIndex()), curve(bootstrappedCurve(swapRates)) {}

    Handle<YieldTermStructure> discountCurve() const {
        Handle<YieldTermStructure> discountCurveHandle(curve);
        return discountCurveHandle;
    }

    std::vector<DiscountPoint> discountFactors() const {
        std::vector<DiscountPoint> points;
        for (std::size_t node = 0; node < curve->dates().size(); ++node) {
            DiscountPoint point = {.date = curve->dates()[node], .discountFactor = curve->data()[node]};
            points.push_back(point);
        }
        return points;
    }

private:
    ext::shared_ptr<OvernightIndex> estrIndex() const {
        ext::shared_ptr<OvernightIndex> overnightIndex = ext::make_shared<OvernightIndex>(
            MarketConventions::overnightIndexName, MarketConventions::overnightFixingDays,
            MarketConventions::overnightCurrency, MarketConventions::calendar, MarketConventions::overnightDayCounter);
        return overnightIndex;
    }

    ext::shared_ptr<OisDiscountCurve> bootstrappedCurve(const std::vector<MarketQuote>& swapRates) const {
        std::vector<ext::shared_ptr<RateHelper>> swapHelpers = swapHelpersFor(swapRates);
        ext::shared_ptr<OisDiscountCurve> oisCurve = ext::make_shared<OisDiscountCurve>(
            MarketConventions::curveSettlementDays, MarketConventions::calendar, swapHelpers,
            MarketConventions::curveDayCounter);
        return oisCurve;
    }

    std::vector<ext::shared_ptr<RateHelper>> swapHelpersFor(const std::vector<MarketQuote>& swapRates) const {
        std::vector<ext::shared_ptr<RateHelper>> swapHelpers;
        for (const MarketQuote& swapRate : swapRates)
            swapHelpers.push_back(swapHelperFor(swapRate));
        return swapHelpers;
    }

    ext::shared_ptr<RateHelper> swapHelperFor(const MarketQuote& swapRate) const {
        ext::shared_ptr<RateHelper> swapHelper = ext::make_shared<OISRateHelper>(
            MarketConventions::oisSettlementDays, swapRate.period(), swapRate.quote(), estr);
        return swapHelper;
    }
};

}
