#pragma once
#include "CdsValuation.hpp"
#include <numeric>

namespace cds {

using namespace QuantLib;

// Bucketed sensitivities: each curve pillar is bumped by one basis point on its own, both curves are
// bootstrapped again and every contract is revalued. One bump gives one column of the matrix.
class Sensitivities {
    PricingInput input;
    CdsDates dates;
    std::vector<double> unbumpedValues;

public:
    explicit Sensitivities(const PricingInput& input)
        : input(input), dates(input.valuationDate),
          unbumpedValues(marketValuesFor(input.oisRates, input.cdsSpreads)) {}

    SensitivityMatrix cs01() const {
        std::vector<std::vector<double>> valueChangesPerPillar;
        for (Size pillar = 0; pillar < input.cdsSpreads.size(); ++pillar)
            valueChangesPerPillar.push_back(valueChangesFor(input.oisRates, bumped(input.cdsSpreads, pillar)));
        return matrixOf(input.cdsSpreads, valueChangesPerPillar);
    }

    SensitivityMatrix ir01() const {
        std::vector<std::vector<double>> valueChangesPerPillar;
        for (Size pillar = 0; pillar < input.oisRates.size(); ++pillar)
            valueChangesPerPillar.push_back(valueChangesFor(bumped(input.oisRates, pillar), input.cdsSpreads));
        return matrixOf(input.oisRates, valueChangesPerPillar);
    }

private:
    std::vector<MarketQuote> bumped(const std::vector<MarketQuote>& quotes, Size pillar) const {
        std::vector<MarketQuote> bumpedQuotes = quotes;
        bumpedQuotes[pillar].value += MarketConventions::sensitivityBump;
        return bumpedQuotes;
    }

    std::vector<double> valueChangesFor(const std::vector<MarketQuote>& oisRates,
                                        const std::vector<MarketQuote>& cdsSpreads) const {
        std::vector<double> bumpedValues = marketValuesFor(oisRates, cdsSpreads);
        std::vector<double> valueChanges;
        for (Size contract = 0; contract < bumpedValues.size(); ++contract)
            valueChanges.push_back(bumpedValues[contract] - unbumpedValues[contract]);
        return valueChanges;
    }

    std::vector<double> marketValuesFor(const std::vector<MarketQuote>& oisRates,
                                        const std::vector<MarketQuote>& cdsSpreads) const {
        OisCurve oisCurve(oisRates);
        CdsCurve cdsCurve(cdsSpreads, input.contractTerms.recoveryRate, oisCurve, dates);
        ext::shared_ptr<PricingEngine> midPointEngine = ext::make_shared<MidPointCdsEngine>(
            cdsCurve.hazardCurve(), input.contractTerms.recoveryRate, oisCurve.discountCurve());
        ExpectedCashFlows expectedCashFlows(input.contractTerms, dates, cdsCurve, oisCurve);
        CdsValuation valuation(input.contractTerms, dates, midPointEngine, expectedCashFlows);
        return valuation.marketValues(input.contracts);
    }

    SensitivityMatrix matrixOf(const std::vector<MarketQuote>& bumpedQuotes,
                               const std::vector<std::vector<double>>& valueChangesPerPillar) const {
        std::vector<std::string> pillars;
        for (const MarketQuote& quote : bumpedQuotes)
            pillars.push_back(quote.tenor);
        std::vector<ContractSensitivity> contractSensitivities;
        for (Size contract = 0; contract < input.contracts.size(); ++contract)
            contractSensitivities.push_back(sensitivityOf(contract, valueChangesPerPillar));
        SensitivityMatrix matrix = {.pillars = pillars, .contracts = contractSensitivities};
        return matrix;
    }

    ContractSensitivity sensitivityOf(Size contract,
                                      const std::vector<std::vector<double>>& valueChangesPerPillar) const {
        std::vector<double> perPillar;
        for (const std::vector<double>& valueChanges : valueChangesPerPillar)
            perPillar.push_back(valueChanges[contract]);
        ContractSensitivity sensitivity = {.tenor = input.contracts[contract].tenor,
                                           .perPillar = perPillar,
                                           .total = std::accumulate(perPillar.begin(), perPillar.end(), 0.0)};
        return sensitivity;
    }
};

}
