#pragma once
#include "CdsCurve.hpp"

namespace cds {

using namespace QuantLib;

class ExpectedCashFlows {
    ContractTerms terms;
    CdsDates dates;
    Handle<DefaultProbabilityTermStructure> hazardCurve;
    Handle<YieldTermStructure> discountCurve;

public:
    ExpectedCashFlows(const ContractTerms& terms, const CdsDates& dates, const CdsCurve& cdsCurve,
                      const OisCurve& oisCurve)
        : terms(terms), dates(dates), hazardCurve(cdsCurve.hazardCurve()), discountCurve(oisCurve.discountCurve()) {}

    std::vector<ExpectedCashFlow> forContract(const CdsContract& contract) const {
        Schedule schedule = dates.paymentScheduleFor(contract.period());
        std::vector<ExpectedCashFlow> cashFlows;
        double cumulativeValue = 0.0;
        for (Size period = 0; period + 1 < schedule.size(); ++period) {
            Date start = schedule[period];
            Date end = schedule[period + 1];
            bool isLastPeriod = period + 2 == schedule.size();
            double premium = -protectionBuyerSign() * expectedPremium(contract, start, end, isLastPeriod);
            double protection = protectionBuyerSign() * expectedProtection(start, end);
            cumulativeValue += premium + protection;
            ExpectedCashFlow cashFlow = {
                .date = end, .premium = premium, .protection = protection, .cumulativeValue = cumulativeValue};
            cashFlows.push_back(cashFlow);
        }
        return cashFlows;
    }

private:
    double expectedPremium(const CdsContract& contract, const Date& start, const Date& end, bool isLastPeriod) const {
        DayCounter dayCounter =
            isLastPeriod ? MarketConventions::cdsLastPeriodDayCounter : MarketConventions::cdsDayCounter;
        Date paymentDate = MarketConventions::calendar.adjust(end, MarketConventions::cdsPaymentConvention);
        Date defaultDate = midpointOf(start, end);

        double couponIfSurvived = terms.notional * contract.spread * dayCounter.yearFraction(start, end);
        double accruedCouponAtDefault = terms.notional * contract.spread * dayCounter.yearFraction(start, defaultDate);

        double expectedCoupon = hazardCurve->survivalProbability(paymentDate) * couponIfSurvived *
                                discountCurve->discount(paymentDate);
        double expectedAccruedCoupon = hazardCurve->defaultProbability(start, end) * accruedCouponAtDefault *
                                       discountCurve->discount(defaultDate);
        return expectedCoupon + expectedAccruedCoupon;
    }

    double expectedProtection(const Date& start, const Date& end) const {
        Date defaultDate = midpointOf(start, end);
        double lossGivenDefault = terms.notional * (1.0 - terms.recoveryRate);
        double expectedLoss = hazardCurve->defaultProbability(start, end) * lossGivenDefault;
        return expectedLoss * discountCurve->discount(defaultDate);
    }

    Date midpointOf(const Date& start, const Date& end) const {
        Date midpoint = start + (end - start) / 2;
        return midpoint;
    }

    double protectionBuyerSign() const {
        return terms.side == Protection::Buyer ? 1.0 : -1.0;
    }
};

}
