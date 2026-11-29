#pragma once
#include "PricingJson.hpp"
#include "TestReport.hpp"

namespace cds {

class EmptyInputTest {
    const PricingJson& json;
    TestReport& report;

public:
    EmptyInputTest(const PricingJson& json, TestReport& report) : json(json), report(report) {}

    void run() const {
        report.beginTest("empty input fields are reported instead of priced as zero");
        std::string emptyOisRate = requestWith("2026-03-02", "null");
        std::string emptyValuationDate = requestWith("", "0.02");
        report.expectErrorMentioning("empty OIS rate", "Enter a value for the OIS rate 1Y",
                                     [this, &emptyOisRate]() { json.readInput(emptyOisRate); });
        report.expectErrorMentioning("empty valuation date", "Enter a valuation date",
                                     [this, &emptyValuationDate]() { json.readInput(emptyValuationDate); });
        report.endTest();
    }

private:
    std::string requestWith(const std::string& valuationDate, const std::string& oisRate) const {
        std::string request = R"({"valuationDate": ")" + valuationDate + R"(",
            "oisRates": [{"tenor": "1Y", "value": )" + oisRate + R"(}],
            "cdsSpreads": [{"tenor": "5Y", "value": 0.01}],
            "contractTerms": {"recoveryRate": 0.4, "notional": 1000000, "side": "BUYER", "upfront": 0},
            "contracts": [{"tenor": "5Y", "spread": 0.015}]})";
        return request;
    }
};

}
