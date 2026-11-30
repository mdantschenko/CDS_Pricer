#pragma once
#include "ExpectedCashFlows.hpp"

namespace cds {

using namespace QuantLib;

class CdsValuation {
    ContractTerms terms;
    CdsDates dates;
    ext::shared_ptr<PricingEngine> engine;
    ExpectedCashFlows expectedCashFlows;

public:
    CdsValuation(const ContractTerms& terms, const CdsDates& dates, const ext::shared_ptr<PricingEngine>& engine,
                 const ExpectedCashFlows& expectedCashFlows)
        : terms(terms), dates(dates), engine(engine), expectedCashFlows(expectedCashFlows) {}

    std::vector<CdsValue> values(const std::vector<CdsContract>& contracts) const {
        std::vector<CdsValue> values;
        for (const CdsContract& contract : contracts)
            values.push_back(valueOf(contract));
        return values;
    }

    std::vector<double> marketValues(const std::vector<CdsContract>& contracts) const {
        std::vector<double> marketValues;
        for (const CdsContract& contract : contracts)
            marketValues.push_back(creditDefaultSwapFor(contract)->NPV());
        return marketValues;
    }

private:
    ext::shared_ptr<CreditDefaultSwap> creditDefaultSwapFor(const CdsContract& contract) const {
        Schedule schedule = dates.paymentScheduleFor(contract.period());
        Date defaultUpfrontDate;
        ext::shared_ptr<Claim> defaultClaim;
        ext::shared_ptr<CreditDefaultSwap> cds = ext::make_shared<CreditDefaultSwap>(
            terms.side, terms.notional, terms.upfront, contract.spread, schedule,
            MarketConventions::cdsPaymentConvention, MarketConventions::cdsDayCounter,
            MarketConventions::cdsSettlesAccrual, MarketConventions::cdsPaysAtDefaultTime, dates.protectionStart(),
            defaultUpfrontDate, defaultClaim, MarketConventions::cdsLastPeriodDayCounter,
            MarketConventions::cdsRebatesAccrual);
        cds->setPricingEngine(engine);
        return cds;
    }

    CdsValue valueOf(const CdsContract& contract) const {
        ext::shared_ptr<CreditDefaultSwap> cds = creditDefaultSwapFor(contract);
        CdsValue value = {.tenor = contract.tenor,
                          .contractSpread = contract.spread,
                          .marketValue = cds->NPV(),
                          .premiumLeg = cds->couponLegNPV() + cds->accrualRebateNPV(),
                          .protectionLeg = cds->defaultLegNPV(),
                          .fairSpread = cds->fairSpread(),
                          .fairUpfront = cds->fairUpfront(),
                          .expectedCashFlows = expectedCashFlows.forSwap(*cds)};
        return value;
    }
};

}
