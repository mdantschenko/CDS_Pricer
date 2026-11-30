#pragma once
#include <ql/quantlib.hpp>

namespace cds {

using namespace QuantLib;

struct MarketQuote {
    std::string tenor;
    double value;

    Period period() const {
        Period tenorPeriod = PeriodParser::parse(tenor);
        return tenorPeriod;
    }

    Handle<Quote> quote() const {
        ext::shared_ptr<Quote> simpleQuote = ext::make_shared<SimpleQuote>(value);
        Handle<Quote> quoteHandle(simpleQuote);
        return quoteHandle;
    }
};

struct CdsContract {
    std::string tenor;
    double spread;

    Period period() const {
        Period tenorPeriod = PeriodParser::parse(tenor);
        return tenorPeriod;
    }
};

struct ContractTerms {
    double recoveryRate;
    double notional;
    Protection::Side side;
    double upfront;
};

struct PricingInput {
    Date valuationDate;
    std::vector<MarketQuote> oisRates;
    std::vector<MarketQuote> cdsSpreads;
    ContractTerms contractTerms;
    std::vector<CdsContract> contracts;
};

struct DiscountPoint {
    Date date;
    double discountFactor;
};

struct DefaultProbabilityPoint {
    Date date;
    double survivalProbability;
    double defaultProbability;
    double defaultProbabilitySincePreviousDate;
};

struct ExpectedCashFlow {
    Date date;
    double premium;
    double protection;
    double cumulativeValue;
};

struct CdsValue {
    std::string tenor;
    double contractSpread;
    double marketValue;
    double premiumLeg;
    double protectionLeg;
    double fairSpread;
    double fairUpfront;
    std::vector<ExpectedCashFlow> expectedCashFlows;
};

struct ContractSensitivity {
    std::string tenor;
    std::vector<double> perPillar;
    double total;
};

struct SensitivityMatrix {
    std::vector<std::string> pillars;
    std::vector<ContractSensitivity> contracts;
};

struct PricingResult {
    std::vector<DiscountPoint> oisCurve;
    std::vector<DefaultProbabilityPoint> cdsCurve;
    std::vector<CdsValue> valuation;
    SensitivityMatrix cs01;
    SensitivityMatrix ir01;
};

}
