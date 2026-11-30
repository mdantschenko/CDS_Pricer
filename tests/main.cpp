#include "CalibrationTest.hpp"
#include "CdsDatesTest.hpp"
#include "EmptyInputTest.hpp"
#include "ExpectedCashFlowsTest.hpp"
#include "SensitivitiesTest.hpp"

using namespace cds;

int main() {
    TestReport report;
    SampleMarket market;
    PricingJson json;

    CalibrationTest(market, report).run();
    ExpectedCashFlowsTest(market, report).run();
    CdsDatesTest(report).run();
    EmptyInputTest(json, report).run();
    SensitivitiesTest(market, report).run();

    return report.exitCode();
}
