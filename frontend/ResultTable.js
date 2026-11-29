class ResultTable {
    constructor(table, columns) {
        this.table = table;
        this.columns = columns;
    }

    show(rows) {
        const bodyRows = rows.map(row => this.bodyRow(row)).join("");
        this.table.innerHTML = `<thead>${this.headerRow()}</thead><tbody>${bodyRows}</tbody>`;
    }

    clear() {
        this.table.innerHTML = "";
    }

    headerRow() {
        const headerCells = this.columns.map(column => `<th>${column.title}</th>`).join("");
        return `<tr>${headerCells}</tr>`;
    }

    bodyRow(row) {
        const bodyCells = this.columns.map(column => `<td>${column.textOf(row)}</td>`).join("");
        return `<tr>${bodyCells}</tr>`;
    }
}
