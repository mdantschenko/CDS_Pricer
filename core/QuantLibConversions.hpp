#pragma once
#include "PricingData.hpp"
#include <ql/quantlib.hpp>

inline QuantLib::Period toPeriod(const std::string& tenor) {
    return QuantLib::PeriodParser::parse(tenor);
}

inline std::string toText(const QuantLib::Date& date) {
    std::ostringstream text;
    text << QuantLib::io::iso_date(date);
    return text.str();
}
