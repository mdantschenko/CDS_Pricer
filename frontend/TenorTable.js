class TenorTable {
    constructor(table, defaultRowsPercent, numberFormat) {
        this.body = table.querySelector("tbody");
        this.numberFormat = numberFormat;
        this.showRows(defaultRowsPercent);
    }

    marketQuotes() {
        return this.rows().map(row => this.marketQuoteOf(row));
    }

    cdsContracts() {
        return this.rows().map(row => this.cdsContractOf(row));
    }

    showRows(rowsPercent) {
        for (const [tenor, percent] of rowsPercent)
            this.addRow(tenor, percent);
    }

    addRow(tenor, percent) {
        const row = this.body.insertRow();
        row.insertCell().textContent = tenor;
        row.insertCell().innerHTML = `<input type="number" step="${FrontendSettings.percentInputStep}" value="${percent}">`;
    }

    marketQuoteOf(row) {
        const marketQuote = { tenor: this.tenorOf(row), value: this.decimalOf(row) };
        return marketQuote;
    }

    cdsContractOf(row) {
        const cdsContract = { tenor: this.tenorOf(row), spread: this.decimalOf(row) };
        return cdsContract;
    }

    rows() {
        return Array.from(this.body.rows);
    }

    tenorOf(row) {
        return row.cells[0].textContent;
    }

    decimalOf(row) {
        return this.numberFormat.decimalFromPercent(row.querySelector("input").value);
    }
}
