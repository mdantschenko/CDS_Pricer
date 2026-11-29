#pragma once
#include "CdsValuation.hpp"

class CdsPricer {
public:
    PricingResult price(const PricingInput& input) const;
};
