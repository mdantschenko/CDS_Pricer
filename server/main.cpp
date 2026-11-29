#include "CdsCurve.hpp"
#include <iostream>

int main() {
    QuantLib::Settings::instance().evaluationDate() = QuantLib::Date(2, QuantLib::March, 2026);

    OisCurve oisCurve({{"1W", 0.019}, {"1M", 0.0191}, {"3M", 0.0193}, {"6M", 0.0196}, {"1Y", 0.02},
                       {"2Y", 0.0208}, {"3Y", 0.0215}, {"5Y", 0.0228}, {"7Y", 0.0238}, {"10Y", 0.0248},
                       {"15Y", 0.0257}, {"20Y", 0.0262}, {"30Y", 0.0266}});
    CdsCurve cdsCurve({{"1Y", 0.0065}, {"2Y", 0.0085}, {"3Y", 0.0105}, {"5Y", 0.0135}, {"7Y", 0.0155},
                       {"10Y", 0.0175}},
                      0.4, oisCurve);

    std::cout.precision(12);
    for (const auto& point : oisCurve.discountFactors())
        std::cout << point.date << "  " << point.discountFactor << std::endl;
    for (const auto& point : cdsCurve.defaultProbabilities())
        std::cout << point.date << "  " << point.survivalProbability << "  " << point.defaultProbability << "  "
                  << point.defaultProbabilitySincePreviousDate << std::endl;
}
