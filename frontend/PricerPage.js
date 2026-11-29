class PricerPage {
    constructor(form, client, oisCurveTable, cdsCurveTable, valuationTable, cashFlowChart, errorMessage) {
        this.form = form;
        this.client = client;
        this.oisCurveTable = oisCurveTable;
        this.cdsCurveTable = cdsCurveTable;
        this.valuationTable = valuationTable;
        this.cashFlowChart = cashFlowChart;
        this.errorMessage = errorMessage;
        this.latestCalculation = 0;
    }

    async calculate() {
        this.latestCalculation += 1;
        const calculation = this.latestCalculation;
        try {
            const result = await this.client.price(this.form.pricingInput());
            if (this.isLatest(calculation))
                this.showResult(result);
        } catch (error) {
            if (this.isLatest(calculation))
                this.showError(error);
        }
    }

    isLatest(calculation) {
        return calculation === this.latestCalculation;
    }

    showResult(result) {
        this.oisCurveTable.show(result.oisCurve);
        this.cdsCurveTable.show(result.cdsCurve);
        this.valuationTable.show(result.valuation);
        this.cashFlowChart.show(result.valuation);
        this.errorMessage.textContent = "";
    }

    showError(error) {
        this.oisCurveTable.clear();
        this.cdsCurveTable.clear();
        this.valuationTable.clear();
        this.cashFlowChart.clear();
        this.errorMessage.textContent = error.message;
    }
}
