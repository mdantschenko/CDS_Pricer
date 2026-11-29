#include "CdsCurve.hpp"

CdsCurve::CdsCurve(const std::vector<MarketQuote>& spreads, double recoveryRate, const OisCurve& oisCurve)
    : valuationDate(QuantLib::Settings::instance().evaluationDate()),
      nextTwentieth(QuantLib::Date(20, valuationDate.month(), valuationDate.year()) +
                    (valuationDate.dayOfMonth() >= 20 ? 1 : 0) * QuantLib::Months) {
    std::vector<QuantLib::ext::shared_ptr<QuantLib::DefaultProbabilityHelper>> spreadHelpers;
    for (const auto& spread : spreads) {
        QuantLib::Handle<QuantLib::Quote> quote(QuantLib::ext::make_shared<QuantLib::SimpleQuote>(spread.value));
        spreadHelpers.push_back(QuantLib::ext::make_shared<QuantLib::SpreadCdsHelper>(
            quote, toPeriod(spread.tenor), 0, QuantLib::TARGET(), QuantLib::Quarterly, QuantLib::Following,
            QuantLib::DateGeneration::TwentiethIMM, QuantLib::Actual360(), recoveryRate,
            oisCurve.discountCurve(), true, true, QuantLib::Date(), QuantLib::Actual360(true)));
    }

    curve = QuantLib::ext::make_shared<QuantLib::PiecewiseDefaultCurve<QuantLib::HazardRate, QuantLib::BackwardFlat>>(
        0, QuantLib::TARGET(), spreadHelpers, QuantLib::Actual365Fixed());
    lastMaturity = maturityFor(spreads.back().tenor);
}

QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> CdsCurve::hazardCurve() const {
    return QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure>(curve);
}

QuantLib::Date CdsCurve::maturityFor(const std::string& tenor) const {
    return nextTwentieth + toPeriod(tenor);
}

std::vector<QuantLib::Date> CdsCurve::quarterlyDates() const {
    std::vector<QuantLib::Date> dates = {valuationDate};
    for (QuantLib::Date date = nextTwentieth; date <= lastMaturity; date += 3 * QuantLib::Months)
        dates.push_back(date);
    return dates;
}

std::vector<DefaultProbabilityPoint> CdsCurve::defaultProbabilities() const {
    std::vector<DefaultProbabilityPoint> points;
    double previousDefaultProbability = 0.0;
    for (const auto& date : quarterlyDates()) {
        double defaultProbability = curve->defaultProbability(date);
        points.push_back({toText(date), 1.0 - defaultProbability, defaultProbability,
                          defaultProbability - previousDefaultProbability});
        previousDefaultProbability = defaultProbability;
    }
    return points;
}
