#pragma once
#include "SampleMarket.hpp"
#include "TestReport.hpp"

namespace cds {

using namespace QuantLib;

class SensitivitiesTest {
    const SampleMarket& market;
    TestReport& report;

public:
    SensitivitiesTest(const SampleMarket& market, TestReport& report) : market(market), report(report) {}

    void run() const {
        checkNoDependenceOnSpreadsBeyondMaturity();
        checkBuyerAndSellerHaveOppositeSensitivities();
    }

private:
    std::vector<CdsContract> contracts() const {
        std::vector<CdsContract> sampleContracts = {{"1Y", 0.015}, {"3Y", 0.002}, {"5Y", 0.020}, {"10Y", 0.010}};
        return sampleContracts;
    }

    void checkNoDependenceOnSpreadsBeyondMaturity() const {
        report.beginTest("a contract's CS01 is zero for CDS spreads beyond its maturity");
        SensitivityMatrix cs01 =
            market.sensitivities(Date(2, March, 2026), market.contractTerms(Protection::Buyer), contracts()).cs01();
        for (const ContractSensitivity& contract : cs01.contracts)
            for (Size pillar = 0; pillar < cs01.pillars.size(); ++pillar)
                if (PeriodParser::parse(contract.tenor) < PeriodParser::parse(cs01.pillars[pillar]))
                    report.expectNear(contract.tenor + " contract, " + cs01.pillars[pillar] + " spread",
                                      contract.perPillar[pillar], 0.0, 1e-6);
        report.endTest();
    }

    void checkBuyerAndSellerHaveOppositeSensitivities() const {
        report.beginTest("the buyer gains when spreads rise, the seller has the opposite CS01 and IR01");
        Date valuationDate(2, March, 2026);
        Sensitivities buyer = market.sensitivities(valuationDate, market.contractTerms(Protection::Buyer), contracts());
        Sensitivities seller =
            market.sensitivities(valuationDate, market.contractTerms(Protection::Seller), contracts());
        SensitivityMatrix buyerCs01 = buyer.cs01();
        SensitivityMatrix sellerCs01 = seller.cs01();
        SensitivityMatrix buyerIr01 = buyer.ir01();
        SensitivityMatrix sellerIr01 = seller.ir01();
        for (Size contract = 0; contract < buyerCs01.contracts.size(); ++contract) {
            std::string tenor = buyerCs01.contracts[contract].tenor;
            report.expectTrue(tenor + " buyer CS01 is positive", buyerCs01.contracts[contract].total > 0.0);
            report.expectNear(tenor + " seller CS01", sellerCs01.contracts[contract].total,
                              -buyerCs01.contracts[contract].total, 1e-6);
            report.expectNear(tenor + " seller IR01", sellerIr01.contracts[contract].total,
                              -buyerIr01.contracts[contract].total, 1e-6);
        }
        report.endTest();
    }
};

}
