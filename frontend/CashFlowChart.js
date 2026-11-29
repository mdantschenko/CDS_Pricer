class CashFlowChart {
    constructor(tenorSelect, quarterlyCanvas, cumulativeCanvas, numberFormat) {
        this.tenorSelect = tenorSelect;
        this.quarterlyCanvas = quarterlyCanvas;
        this.cumulativeCanvas = cumulativeCanvas;
        this.numberFormat = numberFormat;
        this.valuation = [];
        this.charts = [];
        this.tenorSelect.addEventListener("change", () => this.draw());
    }

    show(valuation) {
        this.valuation = valuation;
        this.showTenorChoices();
        this.draw();
    }

    clear() {
        this.valuation = [];
        this.destroyCharts();
    }

    showTenorChoices() {
        const selectedTenor = this.tenorSelect.value;
        const tenors = this.valuation.map(value => value.tenor);
        this.tenorSelect.innerHTML = tenors.map(tenor => `<option>${tenor}</option>`).join("");
        this.tenorSelect.value = tenors.includes(selectedTenor) ? selectedTenor : tenors[tenors.length - 1];
    }

    draw() {
        const selectedValue = this.valuation.find(value => value.tenor === this.tenorSelect.value);
        this.destroyCharts();
        if (selectedValue === undefined)
            return;
        const cashFlows = selectedValue.expectedCashFlows;
        const dates = cashFlows.map(cashFlow => cashFlow.date);
        this.charts.push(new Chart(this.quarterlyCanvas, this.quarterlyChartConfig(dates, cashFlows)));
        this.charts.push(new Chart(this.cumulativeCanvas, this.cumulativeChartConfig(dates, cashFlows)));
    }

    destroyCharts() {
        for (const chart of this.charts)
            chart.destroy();
        this.charts = [];
    }

    quarterlyChartConfig(dates, cashFlows) {
        const protectionBars = {
            label: "Protection",
            data: cashFlows.map(cashFlow => cashFlow.protection),
            backgroundColor: this.cssColor("--protection"),
            borderRadius: 4,
        };
        const premiumBars = {
            label: "Premium",
            data: cashFlows.map(cashFlow => cashFlow.premium),
            backgroundColor: this.cssColor("--premium"),
            borderRadius: 4,
        };
        const config = {
            type: "bar",
            data: { labels: dates, datasets: [protectionBars, premiumBars] },
            options: this.chartOptions(true),
        };
        return config;
    }

    cumulativeChartConfig(dates, cashFlows) {
        const cumulativeLine = {
            label: "Cumulative value",
            data: cashFlows.map(cashFlow => cashFlow.cumulativeValue),
            borderColor: this.cssColor("--cumulative"),
            backgroundColor: this.cssColor("--cumulative"),
            borderWidth: 2,
            pointRadius: 0,
            pointHoverRadius: 5,
        };
        const config = {
            type: "line",
            data: { labels: dates, datasets: [cumulativeLine] },
            options: this.chartOptions(false),
        };
        return config;
    }

    chartOptions(hasSeveralSeries) {
        const options = {
            animation: false,
            responsive: true,
            maintainAspectRatio: false,
            interaction: { mode: "index", intersect: false },
            plugins: {
                legend: {
                    display: hasSeveralSeries,
                    align: "start",
                    labels: { color: this.cssColor("--muted"), boxWidth: 12, boxHeight: 12 },
                },
                tooltip: { callbacks: { label: context => this.tooltipText(context) } },
            },
            scales: {
                x: {
                    stacked: true,
                    grid: { display: false },
                    ticks: { color: this.cssColor("--muted"), maxRotation: 0, autoSkipPadding: 16 },
                },
                y: {
                    stacked: true,
                    border: { display: false },
                    grid: { color: context => this.gridColor(context.tick.value) },
                    ticks: { color: this.cssColor("--muted"), callback: value => this.numberFormat.roundedAmount(value) },
                },
            },
        };
        return options;
    }

    tooltipText(context) {
        const tooltipText = `${context.dataset.label}: ${this.numberFormat.amount(context.parsed.y)}`;
        return tooltipText;
    }

    gridColor(tickValue) {
        return tickValue === 0 ? this.cssColor("--baseline") : this.cssColor("--grid");
    }

    cssColor(variableName) {
        return getComputedStyle(document.documentElement).getPropertyValue(variableName).trim();
    }
}
