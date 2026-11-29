#pragma once
#include "MarketConventions.hpp"

namespace cds {

using namespace QuantLib;

class CdsDates {
    Date valuationDate;

public:
    explicit CdsDates(const Date& valuationDate) : valuationDate(valuationDate) {}

    Schedule paymentScheduleFor(const Period& tenor) const {
        Schedule paymentSchedule(valuationDate, maturityFor(tenor), couponPeriod(), MarketConventions::calendar,
                                 MarketConventions::cdsPaymentConvention, MarketConventions::cdsMaturityConvention,
                                 MarketConventions::cdsDateRule, MarketConventions::cdsEndOfMonth);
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
        Date rollDateOfThisMonth(MarketConventions::cdsRollDay, valuationDate.month(), valuationDate.year());
        Date rollDateOfNextMonth = rollDateOfThisMonth + 1 * Months;
        bool rollDateOfThisMonthHasPassed = valuationDate.dayOfMonth() >= MarketConventions::cdsRollDay;
        return rollDateOfThisMonthHasPassed ? rollDateOfNextMonth : rollDateOfThisMonth;
    }

    Date maturityFor(const Period& tenor) const {
        return nextRollDate() + tenor;
    }
};

}
