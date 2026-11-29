#pragma once
#include "CdsPricer.hpp"

class PricingServer {
public:
    explicit PricingServer(const CdsPricer& pricer);
    void run(int port) const;

private:
    const CdsPricer& pricer;
};
