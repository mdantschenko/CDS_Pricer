class SensitivityTable {
    constructor(table, numberFormat) {
        this.table = table;
        this.numberFormat = numberFormat;
    }

    show(matrix) {
        const bodyRows = matrix.contracts.map(contract => this.bodyRow(contract)).join("");
        this.table.innerHTML = `<thead>${this.headerRow(matrix.pillars)}</thead><tbody>${bodyRows}</tbody>`;
    }

    clear() {
        this.table.innerHTML = "";
    }

    headerRow(pillars) {
        const pillarCells = pillars.map(pillar => `<th>${pillar}</th>`).join("");
        return `<tr><th>Contract</th>${pillarCells}<th class="total">Total</th></tr>`;
    }

    bodyRow(contract) {
        const pillarCells = contract.perPillar.map(value => `<td>${this.numberFormat.sensitivity(value)}</td>`).join("");
        const totalCell = `<td class="total">${this.numberFormat.sensitivity(contract.total)}</td>`;
        return `<tr><td>${contract.tenor}</td>${pillarCells}${totalCell}</tr>`;
    }
}
