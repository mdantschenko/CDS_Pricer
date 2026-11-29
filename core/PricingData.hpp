#pragma once
#include <string>
#include <vector>

struct MarketQuote {
    std::string tenor;
    double value;
};

struct DiscountPoint {
    std::string date;
    double discountFactor;
};

struct DefaultProbabilityPoint {
    std::string date;
    double survivalProbability;
    double defaultProbability;
    double defaultProbabilitySincePreviousDate;
};

struct ContractTerms {
    double recoveryRate;
    double notional;
    std::string side;
    double upfront;
};

struct CdsValue {
    std::string tenor;
    double contractSpread;
    double marketValue;
    double premiumLeg;
    double protectionLeg;
    double check;
    double fairSpread;
    double fairUpfront;
};

struct PricingInput {
    std::string valuationDate;
    std::vector<MarketQuote> oisRates;
    std::vector<MarketQuote> cdsSpreads;
    ContractTerms contract;
    std::vector<MarketQuote> contractSpreads;
};

struct PricingResult {
    std::vector<DiscountPoint> oisCurve;
    std::vector<DefaultProbabilityPoint> cdsCurve;
    std::vector<CdsValue> valuation;
};
