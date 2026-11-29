class Tabs {
    constructor(buttons, panels) {
        this.buttons = buttons;
        this.panels = panels;
        for (const button of buttons)
            button.addEventListener("click", () => this.show(button.dataset.tab));
    }

    show(tabId) {
        for (const button of this.buttons)
            button.classList.toggle(FrontendSettings.activeTabClass, button.dataset.tab === tabId);
        for (const panel of this.panels)
            panel.hidden = panel.id !== tabId;
    }
}
