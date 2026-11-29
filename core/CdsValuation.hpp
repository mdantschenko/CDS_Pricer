#pragma once
#include "CdsDates.hpp"
#include "PricingData.hpp"

namespace cds {

using namespace QuantLib;

class CdsValuation {
    ContractTerms terms;
    CdsDates dates;
    ext::shared_ptr<PricingEngine> engine;

public:
    CdsValuation(const ContractTerms& terms, const CdsDates& dates, const ext::shared_ptr<PricingEngine>& engine)
        : terms(terms), dates(dates), engine(engine) {}

    std::vector<CdsValue> values(const std::vector<CdsContract>& contracts) const {
        std::vector<CdsValue> values;
        for (const CdsContract& contract : contracts)
            values.push_back(valueOf(contract));
        return values;
    }

private:
    ext::shared_ptr<CreditDefaultSwap> creditDefaultSwapFor(const CdsContract& contract) const {
        Schedule schedule = dates.paymentScheduleFor(contract.period());
        Date defaultUpfrontDate;
        ext::shared_ptr<Claim> defaultClaim;
        ext::shared_ptr<CreditDefaultSwap> cds = ext::make_shared<CreditDefaultSwap>(
            terms.side, terms.notional, terms.upfront, contract.spread, schedule,
            MarketConventions::cdsPaymentConvention, MarketConventions::cdsDayCounter,
            MarketConventions::cdsSettlesAccrual, MarketConventions::cdsPaysAtDefaultTime, schedule.startDate(),
            defaultUpfrontDate, defaultClaim, MarketConventions::cdsLastPeriodDayCounter);
        cds->setPricingEngine(engine);
        return cds;
    }

    CdsValue valueOf(const CdsContract& contract) const {
        ext::shared_ptr<CreditDefaultSwap> cds = creditDefaultSwapFor(contract);
        CdsValue value = {.tenor = contract.tenor,
                          .contractSpread = contract.spread,
                          .marketValue = cds->NPV(),
                          .premiumLeg = cds->couponLegNPV(),
                          .protectionLeg = cds->defaultLegNPV(),
                          .legsMinusMarketValue = cds->couponLegNPV() + cds->defaultLegNPV() - cds->NPV(),
                          .fairSpread = cds->fairSpread(),
                          .fairUpfront = cds->fairUpfront()};
        return value;
    }
};

}
