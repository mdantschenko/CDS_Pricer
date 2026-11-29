#pragma once
#include "SampleMarket.hpp"
#include "TestReport.hpp"

namespace cds {

using namespace QuantLib;

class ExpectedCashFlowsTest {
    const SampleMarket& market;
    TestReport& report;

public:
    ExpectedCashFlowsTest(const SampleMarket& market, TestReport& report) : market(market), report(report) {}

    void run() const {
        std::vector<CdsValue> buyerValues = valuesFor(Protection::Buyer);
        std::vector<CdsValue> sellerValues = valuesFor(Protection::Seller);

        report.beginTest("expected cash flows add up to the premium leg, protection leg and market value");
        for (const CdsValue& value : buyerValues)
            checkCashFlowsAddUp("buyer", value);
        for (const CdsValue& value : sellerValues)
            checkCashFlowsAddUp("seller", value);
        report.endTest();
    }

private:
    std::vector<CdsValue> valuesFor(Protection::Side side) const {
        std::vector<CdsContract> offMarketContracts = {{"1Y", 0.015}, {"3Y", 0.002}, {"5Y", 0.020}, {"10Y", 0.010}};
        std::vector<CdsValue> values =
            market.values(Date(2, March, 2026), market.contractTerms(side), offMarketContracts);
        return values;
    }

    void checkCashFlowsAddUp(const std::string& side, const CdsValue& value) const {
        double premiumSum = 0.0;
        double protectionSum = 0.0;
        for (const ExpectedCashFlow& cashFlow : value.expectedCashFlows) {
            premiumSum += cashFlow.premium;
            protectionSum += cashFlow.protection;
        }
        std::string contract = side + " " + value.tenor;
        report.expectNear(contract + " premiums", premiumSum, value.premiumLeg, 1e-6);
        report.expectNear(contract + " protections", protectionSum, value.protectionLeg, 1e-6);
        report.expectNear(contract + " cumulative value", value.expectedCashFlows.back().cumulativeValue,
                          value.marketValue, 1e-6);
    }
};

}
