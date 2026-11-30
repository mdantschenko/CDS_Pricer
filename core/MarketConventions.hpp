#pragma once
#include <ql/quantlib.hpp>

namespace cds {

using namespace QuantLib;

struct MarketConventions {
    static inline const Calendar calendar = TARGET();
    static inline const DayCounter curveDayCounter = Actual365Fixed();

    static inline const std::string overnightIndexName = "ESTR";
    static constexpr Natural overnightFixingDays = 0;
    static inline const Currency overnightCurrency = EURCurrency();
    static inline const DayCounter overnightDayCounter = Actual360();
    static constexpr Natural oisSettlementDays = 2;

    static inline const Calendar cdsCalendar = WeekendsOnly();
    static constexpr Integer cdsSettlementDays = 0;
    static constexpr Frequency cdsCouponFrequency = Quarterly;
    static constexpr BusinessDayConvention cdsPaymentConvention = Following;
    static constexpr BusinessDayConvention cdsMaturityConvention = Unadjusted;
    static constexpr DateGeneration::Rule cdsDateRule = DateGeneration::CDS2015;
    static inline const DayCounter cdsDayCounter = Actual360();
    static inline const DayCounter cdsLastPeriodDayCounter = Actual360(true);
    static constexpr bool cdsSettlesAccrual = true;
    static constexpr bool cdsPaysAtDefaultTime = true;
    static constexpr bool cdsRebatesAccrual = true;
    static constexpr CreditDefaultSwap::PricingModel cdsPricingModel = CreditDefaultSwap::ISDA;

    static constexpr double sensitivityBump = 0.0001;
};

}
