#include "CdsValuation.hpp"

CdsValuation::CdsValuation(const ContractTerms& contract, const OisCurve& oisCurve, const CdsCurve& cdsCurve)
    : contract(contract),
      cdsCurve(cdsCurve),
      engine(QuantLib::ext::make_shared<QuantLib::MidPointCdsEngine>(
          cdsCurve.hazardCurve(), contract.recoveryRate, oisCurve.discountCurve())) {}

CdsValue CdsValuation::value(const MarketQuote& contractSpread) const {
    QuantLib::Date valuationDate = QuantLib::Settings::instance().evaluationDate();
    QuantLib::Schedule schedule(valuationDate, cdsCurve.maturityFor(contractSpread.tenor),
                                QuantLib::Period(3, QuantLib::Months), QuantLib::TARGET(), QuantLib::Following,
                                QuantLib::Unadjusted, QuantLib::DateGeneration::TwentiethIMM, false);
    QuantLib::CreditDefaultSwap cds(toProtectionSide(contract.side), contract.notional, contract.upfront,
                                    contractSpread.value, schedule, QuantLib::Following, QuantLib::Actual360(),
                                    true, true, valuationDate, QuantLib::Date(), nullptr,
                                    QuantLib::Actual360(true));
    cds.setPricingEngine(engine);

    return {contractSpread.tenor,
            contractSpread.value,
            cds.NPV(),
            cds.couponLegNPV(),
            cds.defaultLegNPV(),
            cds.couponLegNPV() + cds.defaultLegNPV() - cds.NPV(),
            cds.fairSpread(),
            cds.fairUpfront()};
}
