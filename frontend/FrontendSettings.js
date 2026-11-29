class FrontendSettings {
    static pricingPath = "/api/price";
    static percent = 100;
    static percentInputStep = 0.01;
    static percentDecimals = 4;
    static amountDecimals = 2;
    static discountFactorDecimals = 8;
    static numberLocale = "en-US";
    static defaultTab = "pricing-tab";
    static activeTabClass = "active";

    static defaultValuationDate = "2026-03-02";
    static defaultRecoveryRatePercent = 40;
    static defaultNotional = 1000000;
    static defaultSide = "BUYER";
    static defaultUpfrontPercent = 0;
    static defaultOisRatesPercent = [
        ["1W", 1.90], ["1M", 1.91], ["2M", 1.92], ["3M", 1.93], ["6M", 1.96], ["9M", 1.98],
        ["1Y", 2.00], ["18M", 2.04], ["2Y", 2.08], ["3Y", 2.15], ["4Y", 2.22], ["5Y", 2.28],
        ["6Y", 2.33], ["7Y", 2.38], ["8Y", 2.41], ["9Y", 2.45], ["10Y", 2.48], ["15Y", 2.57],
        ["20Y", 2.62], ["30Y", 2.66],
    ];
    static defaultSelectedOisTenors = ["1M", "3M", "6M", "1Y", "2Y", "3Y", "5Y", "7Y", "10Y", "15Y", "20Y", "30Y"];
    static defaultCdsSpreadsPercent = [
        ["6M", 0.55], ["1Y", 0.65], ["2Y", 0.85], ["3Y", 1.05], ["4Y", 1.20], ["5Y", 1.35],
        ["7Y", 1.55], ["10Y", 1.75],
    ];
    static defaultContractSpreadsPercent = [
        ["1Y", 1.5], ["2Y", 0.8], ["3Y", 1.0], ["5Y", 2.0], ["7Y", 1.4], ["10Y", 1.0],
    ];
}
