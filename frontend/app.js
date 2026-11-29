const defaultOisRates = [
    ["1M", 1.91], ["3M", 1.93], ["6M", 1.96], ["1Y", 2.0], ["2Y", 2.08], ["3Y", 2.15],
    ["5Y", 2.28], ["7Y", 2.38], ["10Y", 2.48], ["15Y", 2.57], ["20Y", 2.62], ["30Y", 2.66],
];
const defaultCdsSpreads = [["1Y", 0.65], ["2Y", 0.85], ["3Y", 1.05], ["5Y", 1.35], ["7Y", 1.55], ["10Y", 1.75]];
const defaultContractSpreads = [["1Y", 1.5], ["2Y", 0.8], ["3Y", 1.0], ["5Y", 2.0], ["7Y", 1.4], ["10Y", 1.0]];

const asPercent = value => (value * 100).toFixed(4) + " %";
const asAmount = value => value.toLocaleString("en-US", { minimumFractionDigits: 2, maximumFractionDigits: 2 });
const asFactor = value => value.toFixed(8);

class QuoteTable {
    constructor(table, quotes) {
        this.body = table.querySelector("tbody");
        quotes.forEach(([tenor, percent]) => this.addRow(tenor, percent));
    }

    addRow(tenor, percent) {
        const row = this.body.insertRow();
        row.insertCell().textContent = tenor;
        row.insertCell().innerHTML = `<input type="number" step="any" value="${percent}">`;
    }

    quotesAsDecimals() {
        return [...this.body.rows].map(row => ({
            tenor: row.cells[0].textContent,
            value: Number(row.querySelector("input").value) / 100,
        }));
    }
}

class PricingForm {
    constructor(oisRates, cdsSpreads, contractSpreads) {
        this.oisRates = oisRates;
        this.cdsSpreads = cdsSpreads;
        this.contractSpreads = contractSpreads;
    }

    pricingInput() {
        return {
            valuationDate: document.getElementById("valuation-date").value,
            oisRates: this.oisRates.quotesAsDecimals(),
            cdsSpreads: this.cdsSpreads.quotesAsDecimals(),
            contract: {
                recoveryRate: Number(document.getElementById("recovery-rate").value) / 100,
                notional: Number(document.getElementById("notional").value),
                side: document.getElementById("side").value,
                upfront: Number(document.getElementById("upfront").value) / 100,
            },
            contractSpreads: this.contractSpreads.quotesAsDecimals(),
        };
    }
}

class ResultTable {
    constructor(table, columns) {
        this.table = table;
        this.columns = columns;
    }

    show(rows) {
        const header = this.columns.map(([title]) => `<th>${title}</th>`).join("");
        const body = rows
            .map(row => "<tr>" + this.columns.map(([, cell]) => `<td>${cell(row)}</td>`).join("") + "</tr>")
            .join("");
        this.table.innerHTML = `<thead><tr>${header}</tr></thead><tbody>${body}</tbody>`;
    }
}

class PricingClient {
    async price(pricingInput) {
        const response = await fetch("/api/price", { method: "POST", body: JSON.stringify(pricingInput) });
        const body = await response.json();
        if (!response.ok) throw new Error(body.error);
        return body;
    }
}

class PricerPage {
    constructor(form, client, oisCurve, cdsCurve, valuation) {
        this.form = form;
        this.client = client;
        this.oisCurve = oisCurve;
        this.cdsCurve = cdsCurve;
        this.valuation = valuation;
        this.results = document.getElementById("results");
        this.errorMessage = document.getElementById("error-message");
    }

    async calculate() {
        try {
            const result = await this.client.price(this.form.pricingInput());
            this.oisCurve.show(result.oisCurve);
            this.cdsCurve.show(result.cdsCurve);
            this.valuation.show(result.valuation);
            this.errorMessage.textContent = "";
            this.results.hidden = false;
        } catch (error) {
            this.errorMessage.textContent = error.message;
            this.results.hidden = true;
        }
    }
}

const page = new PricerPage(
    new PricingForm(
        new QuoteTable(document.getElementById("ois-rates"), defaultOisRates),
        new QuoteTable(document.getElementById("cds-spreads"), defaultCdsSpreads),
        new QuoteTable(document.getElementById("contract-spreads"), defaultContractSpreads),
    ),
    new PricingClient(),
    new ResultTable(document.getElementById("ois-curve"), [
        ["Date", point => point.date],
        ["Discount factor", point => asFactor(point.discountFactor)],
    ]),
    new ResultTable(document.getElementById("cds-curve"), [
        ["Date", point => point.date],
        ["Survival probability", point => asPercent(point.survivalProbability)],
        ["Default probability until date", point => asPercent(point.defaultProbability)],
        ["Default probability since previous date", point => asPercent(point.defaultProbabilitySincePreviousDate)],
    ]),
    new ResultTable(document.getElementById("valuation"), [
        ["Tenor", value => value.tenor],
        ["Contract spread", value => asPercent(value.contractSpread)],
        ["Market value", value => asAmount(value.marketValue)],
        ["Premium leg", value => asAmount(value.premiumLeg)],
        ["Protection leg", value => asAmount(value.protectionLeg)],
        ["Check", value => asAmount(value.check)],
        ["Fair spread", value => asPercent(value.fairSpread)],
        ["Fair upfront", value => asPercent(value.fairUpfront)],
    ]),
);

document.getElementById("pricing-form").addEventListener("submit", event => {
    event.preventDefault();
    page.calculate();
});
