#pragma once
#include "MarketConventions.hpp"

namespace cds {

using namespace QuantLib;

class CdsDates {
    Date valuationDate;

public:
    explicit CdsDates(const Date& valuationDate) : valuationDate(valuationDate) {}

    Date curveReferenceDate() const {
        return valuationDate;
    }

    Date protectionStart() const {
        return valuationDate + MarketConventions::cdsSettlementDays;
    }

    Schedule paymentScheduleFor(const Period& tenor) const {
        Schedule paymentSchedule = MakeSchedule()
                                       .from(protectionStart())
                                       .to(maturityFor(tenor))
                                       .withFrequency(MarketConventions::cdsCouponFrequency)
                                       .withCalendar(MarketConventions::cdsCalendar)
                                       .withConvention(MarketConventions::cdsPaymentConvention)
                                       .withTerminationDateConvention(MarketConventions::cdsMaturityConvention)
                                       .withRule(MarketConventions::cdsDateRule);
        return paymentSchedule;
    }

    std::vector<Date> quarterlyDatesUpToMaturity(const Period& tenor) const {
        std::vector<Date> dates = {valuationDate};
        for (Date date = nextRollDate(); date <= maturityFor(tenor); date += couponPeriod())
            dates.push_back(date);
        return dates;
    }

private:
    Period couponPeriod() const {
        return Period(MarketConventions::cdsCouponFrequency);
    }

    Date nextRollDate() const {
        Date lastRollDate = previousTwentieth(valuationDate, MarketConventions::cdsDateRule);
        return lastRollDate + couponPeriod();
    }

    Date maturityFor(const Period& tenor) const {
        return cdsMaturity(valuationDate, tenor, MarketConventions::cdsDateRule);
    }
};

}
