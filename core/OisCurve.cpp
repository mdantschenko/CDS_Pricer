#include "OisCurve.hpp"

OisCurve::OisCurve(const std::vector<MarketQuote>& swapRates) {
    auto overnightIndex = QuantLib::ext::make_shared<QuantLib::OvernightIndex>(
        "ESTR", 0, QuantLib::EURCurrency(), QuantLib::TARGET(), QuantLib::Actual360());

    std::vector<QuantLib::ext::shared_ptr<QuantLib::RateHelper>> swapHelpers;
    for (const auto& swapRate : swapRates) {
        QuantLib::Handle<QuantLib::Quote> rate(QuantLib::ext::make_shared<QuantLib::SimpleQuote>(swapRate.value));
        swapHelpers.push_back(QuantLib::ext::make_shared<QuantLib::OISRateHelper>(
            2, toPeriod(swapRate.tenor), rate, overnightIndex));
    }

    curve = QuantLib::ext::make_shared<QuantLib::PiecewiseYieldCurve<QuantLib::Discount, QuantLib::LogLinear>>(
        0, QuantLib::TARGET(), swapHelpers, QuantLib::Actual365Fixed());
}

QuantLib::Handle<QuantLib::YieldTermStructure> OisCurve::discountCurve() const {
    return QuantLib::Handle<QuantLib::YieldTermStructure>(curve);
}

std::vector<DiscountPoint> OisCurve::discountFactors() const {
    std::vector<DiscountPoint> points;
    for (std::size_t node = 0; node < curve->dates().size(); ++node)
        points.push_back({toText(curve->dates()[node]), curve->data()[node]});
    return points;
}
