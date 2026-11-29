class PricingForm {
    constructor(oisRates, cdsSpreads, contracts, numberFormat) {
        this.oisRates = oisRates;
        this.cdsSpreads = cdsSpreads;
        this.contracts = contracts;
        this.numberFormat = numberFormat;
        this.showDefaultContractTerms();
    }

    pricingInput() {
        const pricingInput = {
            valuationDate: this.field("valuation-date").value,
            oisRates: this.oisRates.marketQuotes(),
            cdsSpreads: this.cdsSpreads.marketQuotes(),
            contractTerms: this.contractTerms(),
            contracts: this.contracts.cdsContracts(),
        };
        return pricingInput;
    }

    contractTerms() {
        const contractTerms = {
            recoveryRate: this.numberFormat.decimalFromPercent(this.field("recovery-rate").value),
            notional: this.numberFormat.numberOrEmpty(this.field("notional").value),
            side: this.field("side").value,
            upfront: this.numberFormat.decimalFromPercent(this.field("upfront").value),
        };
        return contractTerms;
    }

    showDefaultContractTerms() {
        this.field("valuation-date").value = FrontendSettings.defaultValuationDate;
        this.field("recovery-rate").value = FrontendSettings.defaultRecoveryRatePercent;
        this.field("notional").value = FrontendSettings.defaultNotional;
        this.field("side").value = FrontendSettings.defaultSide;
        this.field("upfront").value = FrontendSettings.defaultUpfrontPercent;
        this.field("recovery-rate").step = FrontendSettings.percentInputStep;
        this.field("upfront").step = FrontendSettings.percentInputStep;
    }

    field(id) {
        return document.getElementById(id);
    }
}
