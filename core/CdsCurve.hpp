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
          discountCurve(discountCurveCovering(spreads, oisCurve)),
          quarterlyDates(dates.quarterlyDatesUpToMaturity(longestSpreadOf(spreads).period())),
          curve(bootstrappedCurve(spreads, dates.curveReferenceDate())) {}

    Handle<DefaultProbabilityTermStructure> hazardCurve() const {
        Handle<DefaultProbabilityTermStructure> hazardCurveHandle(curve);
        return hazardCurveHandle;
    }

    std::vector<Date> nodeDates() const {
        return curve->dates();
    }

    ext::shared_ptr<PricingEngine> pricingEngine() const {
        ext::shared_ptr<PricingEngine> isdaEngine =
            ext::make_shared<IsdaCdsEngine>(hazardCurve(), recoveryRate, discountCurve, false, IsdaCdsEngine::Taylor,
                                            IsdaCdsEngine::HalfDayBias, IsdaCdsEngine::Piecewise);
        return isdaEngine;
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
    MarketQuote longestSpreadOf(const std::vector<MarketQuote>& spreads) const {
        if (spreads.empty())
            throw std::invalid_argument("Enter at least one CDS spread.");
        MarketQuote longestSpread = spreads.front();
        for (const MarketQuote& spread : spreads)
            if (longestSpread.period() < spread.period())
                longestSpread = spread;
        return longestSpread;
    }

    Handle<YieldTermStructure> discountCurveCovering(const std::vector<MarketQuote>& spreads,
                                                     const OisCurve& oisCurve) const {
        MarketQuote longestSpread = longestSpreadOf(spreads);
        if (oisCurve.longestTenor() < longestSpread.period())
            throw std::invalid_argument("Select an OIS tenor at least as long as the longest CDS tenor (" +
                                        longestSpread.tenor + ").");
        Handle<YieldTermStructure> coveringDiscountCurve = oisCurve.discountCurve();
        return coveringDiscountCurve;
    }

    ext::shared_ptr<HazardRateCurve> bootstrappedCurve(const std::vector<MarketQuote>& spreads,
                                                       const Date& referenceDate) const {
        std::vector<ext::shared_ptr<DefaultProbabilityHelper>> spreadHelpers = spreadHelpersFor(spreads);
        ext::shared_ptr<HazardRateCurve> hazardRateCurve =
            ext::make_shared<HazardRateCurve>(referenceDate, spreadHelpers, MarketConventions::curveDayCounter);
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
            spread.quote(), spread.period(), MarketConventions::cdsSettlementDays, MarketConventions::cdsCalendar,
            MarketConventions::cdsCouponFrequency, MarketConventions::cdsPaymentConvention,
            MarketConventions::cdsDateRule, MarketConventions::cdsDayCounter, recoveryRate, discountCurve,
            MarketConventions::cdsSettlesAccrual, MarketConventions::cdsPaysAtDefaultTime, defaultStartDate,
            MarketConventions::cdsLastPeriodDayCounter, MarketConventions::cdsRebatesAccrual,
            MarketConventions::cdsPricingModel);
        return spreadHelper;
    }
};

}
