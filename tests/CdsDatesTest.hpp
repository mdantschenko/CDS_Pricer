#pragma once
#include "CdsDates.hpp"
#include "TestReport.hpp"

namespace cds {

using namespace QuantLib;

class CdsDatesTest {
    TestReport& report;

public:
    explicit CdsDatesTest(TestReport& report) : report(report) {}

    void run() const {
        report.beginTest("the first roll date is the next 20th of March, June, September or December, on the 20th "
                         "itself the one after");
        checkFirstRollDate("before the 20th", Date(2, March, 2026), Date(20, March, 2026));
        checkFirstRollDate("on the 20th of a month without roll date", Date(20, May, 2026), Date(20, June, 2026));
        checkFirstRollDate("on the roll date", Date(20, June, 2026), Date(20, September, 2026));
        checkFirstRollDate("after the 20th in December", Date(21, December, 2026), Date(20, March, 2027));
        report.endTest();
    }

private:
    void checkFirstRollDate(const std::string& situation, const Date& valuationDate,
                            const Date& expectedRollDate) const {
        CdsDates dates(valuationDate);
        std::vector<Date> quarterlyDates = dates.quarterlyDatesUpToMaturity(Period(1, Years));
        report.expectTrue(situation, quarterlyDates[1] == expectedRollDate);
    }
};

}
