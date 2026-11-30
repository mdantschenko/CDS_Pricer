#pragma once
#include "CdsCurve.hpp"

namespace cds {

using namespace QuantLib;

// Splits the legs of the IsdaCdsEngine into the coupon periods of a contract. It uses the engine's formulas,
// so the periods add up to the premium leg, the protection leg and the market value.
class ExpectedCashFlows {
    static constexpr double taylorExpansionLimit = 1e-4;
    static constexpr double halfDayBias = 1.0 / 730.0;
    static constexpr double accrualDaysPerYear = 365.0 / 360.0;

    struct CurvePoint {
        double time;
        double discountFactor;
        double survivalProbability;
    };

    ContractTerms terms;
    Handle<DefaultProbabilityTermStructure> hazardCurve;
    Handle<YieldTermStructure> discountCurve;
    std::vector<Date> curveNodes;

public:
    ExpectedCashFlows(const ContractTerms& terms, const CdsCurve& cdsCurve, const OisCurve& oisCurve)
        : terms(terms), hazardCurve(cdsCurve.hazardCurve()), discountCurve(oisCurve.discountCurve()),
          curveNodes(nodesOfBothCurves(cdsCurve, oisCurve)) {}

    std::vector<ExpectedCashFlow> forSwap(const CreditDefaultSwap& cds) const {
        Date valuationDate = discountCurve->referenceDate();
        Date protectionStart = std::max(cds.protectionStartDate(), valuationDate + 1);
        Date protectedFrom = protectionStart - 1;
        std::vector<ExpectedCashFlow> cashFlows;
        double cumulativeValue = 0.0;
        for (const ext::shared_ptr<CashFlow>& cashFlow : cds.coupons()) {
            ext::shared_ptr<FixedRateCoupon> coupon = ext::dynamic_pointer_cast<FixedRateCoupon>(cashFlow);
            if (coupon->accrualEndDate() <= protectedFrom)
                continue;
            double premium = -protectionBuyerSign() * (expectedCoupon(*coupon, protectionStart) +
                                                       expectedAccruedCouponAtDefault(*coupon, protectionStart));
            if (cashFlows.empty())
                premium += protectionBuyerSign() * accrualRebate(cds, valuationDate);
            Date periodStart = std::max(coupon->accrualStartDate(), protectedFrom);
            double protection = protectionBuyerSign() * expectedProtection(periodStart, coupon->accrualEndDate());
            cumulativeValue += premium + protection;
            ExpectedCashFlow expectedCashFlow = {
                .date = coupon->date(), .premium = premium, .protection = protection, .cumulativeValue = cumulativeValue};
            cashFlows.push_back(expectedCashFlow);
        }
        return cashFlows;
    }

private:
    std::vector<Date> nodesOfBothCurves(const CdsCurve& cdsCurve, const OisCurve& oisCurve) const {
        std::vector<Date> hazardNodes = cdsCurve.nodeDates();
        std::vector<Date> discountNodes = oisCurve.nodeDates();
        std::vector<Date> nodes;
        std::set_union(discountNodes.begin(), discountNodes.end(), hazardNodes.begin(), hazardNodes.end(),
                       std::back_inserter(nodes));
        return nodes;
    }

    double expectedCoupon(const FixedRateCoupon& coupon, const Date& protectionStart) const {
        if (coupon.hasOccurred(protectionStart, false))
            return 0.0;
        return coupon.amount() * discountCurve->discount(coupon.date()) *
               hazardCurve->survivalProbability(coupon.date() - 1);
    }

    double expectedAccruedCouponAtDefault(const FixedRateCoupon& coupon, const Date& protectionStart) const {
        if (detail::simple_event(coupon.accrualEndDate()).hasOccurred(protectionStart, false))
            return 0.0;
        Date start = std::max(coupon.accrualStartDate(), protectionStart) - 1;
        Date end = coupon.date() - 1;
        double accrualStartTime = discountCurve->timeFromReference(coupon.accrualStartDate() - 1) - halfDayBias;
        std::vector<Date> dates = datesWithNodesBetween(start, end);
        double accruedCoupon = 0.0;
        for (Size interval = 0; interval + 1 < dates.size(); ++interval) {
            CurvePoint from = curvePointAt(dates[interval]);
            CurvePoint to = curvePointAt(dates[interval + 1]);
            double hazard = std::log(from.survivalProbability) - std::log(to.survivalProbability);
            double forwardPlusHazard = std::log(from.discountFactor) - std::log(to.discountFactor) + hazard;
            double survivingFrom = from.discountFactor * from.survivalProbability;
            double survivingTo = to.discountFactor * to.survivalProbability;
            double timeSinceAccrualStart = from.time - accrualStartTime;
            double intervalTime = to.time - from.time;
            if (forwardPlusHazard < taylorExpansionLimit) {
                double x = forwardPlusHazard;
                accruedCoupon += hazard * survivingFrom *
                                 (timeSinceAccrualStart * (1.0 - x / 2.0 + x * x / 6.0 - x * x * x / 24.0) +
                                  intervalTime * (0.5 - x / 3.0 + x * x / 8.0 - x * x * x / 30.0));
            } else {
                accruedCoupon += hazard / forwardPlusHazard *
                                 (intervalTime * ((survivingFrom - survivingTo) / forwardPlusHazard - survivingTo) +
                                  timeSinceAccrualStart * (survivingFrom - survivingTo));
            }
        }
        return accruedCoupon * terms.notional * coupon.rate() * accrualDaysPerYear;
    }

    double expectedProtection(const Date& start, const Date& end) const {
        std::vector<Date> dates = datesWithNodesBetween(start, end);
        double expectedLossFraction = 0.0;
        for (Size interval = 0; interval + 1 < dates.size(); ++interval) {
            CurvePoint from = curvePointAt(dates[interval]);
            CurvePoint to = curvePointAt(dates[interval + 1]);
            double hazard = std::log(from.survivalProbability) - std::log(to.survivalProbability);
            double forwardPlusHazard = std::log(from.discountFactor) - std::log(to.discountFactor) + hazard;
            double survivingFrom = from.discountFactor * from.survivalProbability;
            double survivingTo = to.discountFactor * to.survivalProbability;
            if (forwardPlusHazard < taylorExpansionLimit) {
                double x = forwardPlusHazard;
                expectedLossFraction += survivingFrom * hazard *
                                        (1.0 - x / 2.0 + x * x / 6.0 - x * x * x / 24.0 + x * x * x * x / 120.0);
            } else {
                expectedLossFraction += hazard / forwardPlusHazard * (survivingFrom - survivingTo);
            }
        }
        double lossGivenDefault = terms.notional * (1.0 - terms.recoveryRate);
        return expectedLossFraction * lossGivenDefault;
    }

    double accrualRebate(const CreditDefaultSwap& cds, const Date& valuationDate) const {
        const ext::shared_ptr<SimpleCashFlow>& rebate = cds.accrualRebate();
        if (!rebate || rebate->amount() == 0.0 || rebate->hasOccurred(valuationDate, false))
            return 0.0;
        return rebate->amount() * discountCurve->discount(rebate->date());
    }

    std::vector<Date> datesWithNodesBetween(const Date& start, const Date& end) const {
        std::vector<Date> dates = {start};
        auto firstNode = std::upper_bound(curveNodes.begin(), curveNodes.end(), start);
        auto endOfNodes = std::lower_bound(curveNodes.begin(), curveNodes.end(), end);
        if (firstNode < endOfNodes)
            dates.insert(dates.end(), firstNode, endOfNodes);
        dates.push_back(end);
        return dates;
    }

    CurvePoint curvePointAt(const Date& date) const {
        CurvePoint point = {.time = discountCurve->timeFromReference(date),
                            .discountFactor = discountCurve->discount(date),
                            .survivalProbability = hazardCurve->survivalProbability(date)};
        return point;
    }

    double protectionBuyerSign() const {
        return terms.side == Protection::Buyer ? 1.0 : -1.0;
    }
};

}
