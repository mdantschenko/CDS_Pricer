#pragma once
#include "CdsDates.hpp"
#include "OisCurve.hpp"

namespace cds {

using namespace QuantLib;

class CdsCurve {
    using HazardRateCurve = PiecewiseDefaultCurve<HazardRate, BackwardFlat>;

    double recoveryRate;
    Handle<YieldTermStructure> discountCurve;
    std::vector<Date> quarterlyDates;
    ext::shared_ptr<HazardRateCurve> curve;

public:
    CdsCurve(const std::vector<MarketQuote>& spreads, double recoveryRate, const OisCurve& oisCurve,
             const CdsDates& dates)
        : recoveryRate(recoveryRate),
          discountCurve(oisCurve.discountCurve()),
          quarterlyDates(dates.quarterlyDatesUpToMaturity(longestTenorOf(spreads))),
          curve(bootstrappedCurve(spreads)) {}

    Handle<DefaultProbabilityTermStructure> hazardCurve() const {
        Handle<DefaultProbabilityTermStructure> hazardCurveHandle(curve);
        return hazardCurveHandle;
    }

    std::vector<DefaultProbabilityPoint> defaultProbabilities() const {
        std::vector<DefaultProbabilityPoint> points;
        double previousDefaultProbability = 0.0;
        for (const Date& date : quarterlyDates) {
            double defaultProbability = curve->defaultProbability(date);
            DefaultProbabilityPoint point = {
                .date = date,
                .survivalProbability = 1.0 - defaultProbability,
                .defaultProbability = defaultProbability,
                .defaultProbabilitySincePreviousDate = defaultProbability - previousDefaultProbability};
            points.push_back(point);
            previousDefaultProbability = defaultProbability;
        }
        return points;
    }

private:
    Period longestTenorOf(const std::vector<MarketQuote>& spreads) const {
        if (spreads.empty())
            throw std::invalid_argument("CDS spreads must not be empty");
        Period longestTenor = spreads.front().period();
        for (const MarketQuote& spread : spreads)
            longestTenor = std::max(longestTenor, spread.period());
        return longestTenor;
    }

    ext::shared_ptr<HazardRateCurve> bootstrappedCurve(const std::vector<MarketQuote>& spreads) const {
        std::vector<ext::shared_ptr<DefaultProbabilityHelper>> spreadHelpers = spreadHelpersFor(spreads);
        ext::shared_ptr<HazardRateCurve> hazardRateCurve = ext::make_shared<HazardRateCurve>(
            MarketConventions::curveSettlementDays, MarketConventions::calendar, spreadHelpers,
            MarketConventions::curveDayCounter);
        return hazardRateCurve;
    }

    std::vector<ext::shared_ptr<DefaultProbabilityHelper>> spreadHelpersFor(
        const std::vector<MarketQuote>& spreads) const {
        std::vector<ext::shared_ptr<DefaultProbabilityHelper>> spreadHelpers;
        for (const MarketQuote& spread : spreads)
            spreadHelpers.push_back(spreadHelperFor(spread));
        return spreadHelpers;
    }

    ext::shared_ptr<DefaultProbabilityHelper> spreadHelperFor(const MarketQuote& spread) const {
        Date defaultStartDate;
        ext::shared_ptr<DefaultProbabilityHelper> spreadHelper = ext::make_shared<SpreadCdsHelper>(
            spread.quote(), spread.period(), MarketConventions::cdsSettlementDays, MarketConventions::calendar,
            MarketConventions::cdsCouponFrequency, MarketConventions::cdsPaymentConvention,
            MarketConventions::cdsDateRule, MarketConventions::cdsDayCounter, recoveryRate, discountCurve,
            MarketConventions::cdsSettlesAccrual, MarketConventions::cdsPaysAtDefaultTime, defaultStartDate,
            MarketConventions::cdsLastPeriodDayCounter);
        return spreadHelper;
    }
};

}
