#pragma once
#include "OisCurve.hpp"

class CdsCurve {
public:
    CdsCurve(const std::vector<MarketQuote>& spreads, double recoveryRate, const OisCurve& oisCurve);
    QuantLib::Handle<QuantLib::DefaultProbabilityTermStructure> hazardCurve() const;
    QuantLib::Date maturityFor(const std::string& tenor) const;
    std::vector<DefaultProbabilityPoint> defaultProbabilities() const;

private:
    std::vector<QuantLib::Date> quarterlyDates() const;

    QuantLib::ext::shared_ptr<QuantLib::PiecewiseDefaultCurve<QuantLib::HazardRate, QuantLib::BackwardFlat>> curve;
    QuantLib::Date valuationDate;
    QuantLib::Date nextTwentieth;
    QuantLib::Date lastMaturity;
};
