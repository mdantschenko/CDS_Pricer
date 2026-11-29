function main() {
    const numberFormat = new NumberFormat();

    const form = new PricingForm(
        new TenorTable(document.getElementById("ois-rates"), FrontendSettings.defaultOisRatesPercent, numberFormat),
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
        new ResultColumn("Market value", value => numberFormat.amount(value.marketValue)),
        new ResultColumn("Premium leg", value => numberFormat.amount(value.premiumLeg)),
        new ResultColumn("Protection leg", value => numberFormat.amount(value.protectionLeg)),
        new ResultColumn("Premium + protection - market value",
                         value => numberFormat.amount(value.legsMinusMarketValue)),
        new ResultColumn("Fair spread", value => numberFormat.percent(value.fairSpread)),
        new ResultColumn("Fair upfront", value => numberFormat.percent(value.fairUpfront)),
    ]);

    const page = new PricerPage(form, new PricingClient(), oisCurveTable, cdsCurveTable, valuationTable,
                                document.getElementById("results"), document.getElementById("error-message"));

    document.getElementById("pricing-form").addEventListener("submit", event => {
        event.preventDefault();
        page.calculate();
    });
}

main();
