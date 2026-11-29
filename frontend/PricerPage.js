class PricerPage {
    constructor(form, client, oisCurveTable, cdsCurveTable, valuationTable, results, errorMessage) {
        this.form = form;
        this.client = client;
        this.oisCurveTable = oisCurveTable;
        this.cdsCurveTable = cdsCurveTable;
        this.valuationTable = valuationTable;
        this.results = results;
        this.errorMessage = errorMessage;
    }

    async calculate() {
        try {
            this.showResult(await this.client.price(this.form.pricingInput()));
        } catch (error) {
            this.showError(error);
        }
    }

    showResult(result) {
        this.oisCurveTable.show(result.oisCurve);
        this.cdsCurveTable.show(result.cdsCurve);
        this.valuationTable.show(result.valuation);
        this.errorMessage.textContent = "";
        this.results.hidden = false;
    }

    showError(error) {
        this.errorMessage.textContent = error.message;
        this.results.hidden = true;
    }
}
