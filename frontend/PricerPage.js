class PricerPage {
    constructor(form, client, oisCurveTable, cdsCurveTable, valuationTable, cs01Table, ir01Table, cashFlowChart,
                errorMessage) {
        this.form = form;
        this.client = client;
        this.oisCurveTable = oisCurveTable;
        this.cdsCurveTable = cdsCurveTable;
        this.valuationTable = valuationTable;
        this.cs01Table = cs01Table;
        this.ir01Table = ir01Table;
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
        this.cs01Table.show(result.cs01);
        this.ir01Table.show(result.ir01);
        this.cashFlowChart.show(result.valuation);
        this.errorMessage.textContent = "";
    }

    showError(error) {
        this.oisCurveTable.clear();
        this.cdsCurveTable.clear();
        this.valuationTable.clear();
        this.cs01Table.clear();
        this.ir01Table.clear();
        this.cashFlowChart.clear();
        this.errorMessage.textContent = error.message;
    }
}
