#include "CdsPricer.hpp"
#include <iostream>

int main() {
    CdsPricer pricer;
    PricingResult result = pricer.price(
        {"2026-03-02",
         {{"1M", 0.0191}, {"3M", 0.0193}, {"6M", 0.0196}, {"1Y", 0.02}, {"2Y", 0.0208},
          {"3Y", 0.0215}, {"5Y", 0.0228}, {"7Y", 0.0238}, {"10Y", 0.0248}, {"15Y", 0.0257}, {"20Y", 0.0262},
          {"30Y", 0.0266}},
         {{"1Y", 0.0065}, {"2Y", 0.0085}, {"3Y", 0.0105}, {"5Y", 0.0135}, {"7Y", 0.0155}, {"10Y", 0.0175}},
         {0.4, 1000000, "BUYER", 0},
         {{"1Y", 0.015}, {"2Y", 0.008}, {"3Y", 0.01}, {"5Y", 0.02}, {"7Y", 0.014}, {"10Y", 0.01}}});

    std::cout.precision(12);
    for (const auto& value : result.valuation)
        std::cout << value.tenor << "  " << value.marketValue << "  " << value.fairSpread << std::endl;
}
