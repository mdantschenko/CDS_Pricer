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
