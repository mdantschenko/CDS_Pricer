function main() {
    const numberFormat = new NumberFormat();

    const oisRates = new TenorTable(document.getElementById("ois-rates"), FrontendSettings.defaultOisRatesPercent,
                                    numberFormat);
    const oisTenorPicker = new TenorPicker(document.getElementById("ois-tenor-picker"),
                                           FrontendSettings.defaultOisRatesPercent.map(([tenor]) => tenor),
                                           FrontendSettings.defaultSelectedOisTenors, oisRates);

    const form = new PricingForm(
        oisRates,
        new TenorTable(document.getElementById("cds-spreads"), FrontendSettings.defaultCdsSpreadsPercent, numberFormat),
        new TenorTable(document.getElementById("contract-spreads"), FrontendSettings.defaultContractSpreadsPercent,
                       numberFormat),
        numberFormat,
    );

    const oisCurveTable = new ResultTable(document.getElementById("ois-curve"), [
        new ResultColumn("Date", point => point.date),
        new ResultColumn("Discount factor", point => numberFormat.discountFactor(point.discountFactor)),
    ]);

    const cdsCurveTable = new ResultTable(document.getElementById("cds-curve"), [
        new ResultColumn("Date", point => point.date),
        new ResultColumn("Survival probability", point => numberFormat.percent(point.survivalProbability)),
        new ResultColumn("Default probability until date", point => numberFormat.percent(point.defaultProbability)),
        new ResultColumn("Default probability since previous date",
                         point => numberFormat.percent(point.defaultProbabilitySincePreviousDate)),
    ]);

    const valuationTable = new ResultTable(document.getElementById("valuation"), [
        new ResultColumn("Tenor", value => value.tenor),
        new ResultColumn("Contract spread", value => numberFormat.percent(value.contractSpread)),
        new ResultColumn("Market value (EUR)", value => numberFormat.amount(value.marketValue)),
        new ResultColumn("Premium leg (EUR)", value => numberFormat.amount(value.premiumLeg)),
        new ResultColumn("Protection leg (EUR)", value => numberFormat.amount(value.protectionLeg)),
        new ResultColumn("Fair spread", value => numberFormat.percent(value.fairSpread)),
        new ResultColumn("Fair upfront", value => numberFormat.percent(value.fairUpfront)),
    ]);

    const cashFlowChart = new CashFlowChart(document.getElementById("cash-flow-tenor"),
                                            document.getElementById("quarterly-cash-flows"),
                                            document.getElementById("cumulative-value"), numberFormat);

    const cs01Table = new SensitivityTable(document.getElementById("cs01"), numberFormat);
    const ir01Table = new SensitivityTable(document.getElementById("ir01"), numberFormat);

    const page = new PricerPage(form, new PricingClient(), oisCurveTable, cdsCurveTable, valuationTable, cs01Table,
                                ir01Table, cashFlowChart, document.getElementById("error-message"));

    const tabs = new Tabs(Array.from(document.querySelectorAll(".tab")),
                          Array.from(document.querySelectorAll(".tab-panel")));
    tabs.show(FrontendSettings.defaultTab);

    document.getElementById("pricing-inputs").addEventListener("input", () => page.calculate());
    page.calculate();
}

main();
