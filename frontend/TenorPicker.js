class TenorPicker {
    constructor(dropdown, tenors, selectedTenors, tenorTable) {
        this.summary = dropdown.querySelector("summary");
        this.choices = dropdown.querySelector(".tenor-choices");
        this.tenorTable = tenorTable;
        this.showChoices(tenors, selectedTenors);
        this.choices.addEventListener("input", () => this.applySelection());
        this.applySelection();
    }

    showChoices(tenors, selectedTenors) {
        for (const tenor of tenors) {
            const checked = selectedTenors.includes(tenor) ? "checked" : "";
            const choice = `<label><input type="checkbox" value="${tenor}" ${checked}>${tenor}</label>`;
            this.choices.insertAdjacentHTML("beforeend", choice);
        }
    }

    applySelection() {
        const selectedTenors = this.selectedTenors();
        this.tenorTable.showOnly(selectedTenors);
        this.summary.textContent = `Tenors (${selectedTenors.length} of ${this.checkboxes().length})`;
    }

    selectedTenors() {
        const checkedBoxes = this.checkboxes().filter(checkbox => checkbox.checked);
        return checkedBoxes.map(checkbox => checkbox.value);
    }

    checkboxes() {
        return Array.from(this.choices.querySelectorAll("input"));
    }
}
