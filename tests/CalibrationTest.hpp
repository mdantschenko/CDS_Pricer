#pragma once
#include "SampleMarket.hpp"
#include "TestReport.hpp"

namespace cds {

using namespace QuantLib;

class CalibrationTest {
    const SampleMarket& market;
    TestReport& report;

public:
    CalibrationTest(const SampleMarket& market, TestReport& report) : market(market), report(report) {}

    void run() const {
        report.beginTest("a CDS at the market spread of its tenor is worth zero");
        std::vector<Date> valuationDates = {Date(2, March, 2026), Date(20, May, 2026), Date(21, December, 2026)};
        for (const Date& valuationDate : valuationDates)
            checkContractsAtMarketSpread(valuationDate);
        report.endTest();
    }

private:
    void checkContractsAtMarketSpread(const Date& valuationDate) const {
        std::vector<CdsContract> contractsAtMarketSpread;
        for (const MarketQuote& spread : market.cdsSpreads())
            contractsAtMarketSpread.push_back({.tenor = spread.tenor, .spread = spread.value});

        ContractTerms terms = market.contractTerms(Protection::Buyer);
        std::vector<CdsValue> values = market.values(valuationDate, terms, contractsAtMarketSpread);
        for (const CdsValue& value : values)
            report.expectNear(value.tenor + " on " + textOf(valuationDate), value.marketValue, 0.0, 1e-4);
    }

    std::string textOf(const Date& date) const {
        std::ostringstream text;
        text << io::iso_date(date);
        return text.str();
    }
};

}
