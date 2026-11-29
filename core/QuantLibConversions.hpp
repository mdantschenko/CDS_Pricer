#pragma once
#include "PricingData.hpp"
#include <ql/quantlib.hpp>

inline QuantLib::Date toDate(const std::string& isoDate) {
    return QuantLib::DateParser::parseISO(isoDate);
}

inline QuantLib::Period toPeriod(const std::string& tenor) {
    return QuantLib::PeriodParser::parse(tenor);
}

inline std::string toText(const QuantLib::Date& date) {
    std::ostringstream text;
    text << QuantLib::io::iso_date(date);
    return text.str();
}

inline QuantLib::Protection::Side toProtectionSide(const std::string& side) {
    return side == "BUYER" ? QuantLib::Protection::Buyer : QuantLib::Protection::Seller;
}
