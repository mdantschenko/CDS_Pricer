class NumberFormat {
    percent(decimal) {
        const percentNumber = (decimal * FrontendSettings.percent).toFixed(FrontendSettings.percentDecimals);
        return percentNumber + " %";
    }

    amount(value) {
        const fractionDigits = {
            minimumFractionDigits: FrontendSettings.amountDecimals,
            maximumFractionDigits: FrontendSettings.amountDecimals,
        };
        const amountText = value.toLocaleString(FrontendSettings.numberLocale, fractionDigits);
        return amountText;
    }

    sensitivity(value) {
        const rounded = Number(value.toFixed(FrontendSettings.amountDecimals));
        const withoutNegativeZero = rounded === 0 ? 0 : rounded;
        return this.amount(withoutNegativeZero);
    }

    roundedAmount(value) {
        return value.toLocaleString(FrontendSettings.numberLocale, { maximumFractionDigits: 0 });
    }

    discountFactor(value) {
        return value.toFixed(FrontendSettings.discountFactorDecimals);
    }

    numberOrEmpty(text) {
        return text.trim() === "" ? null : Number(text);
    }

    decimalFromPercent(percentText) {
        const percent = this.numberOrEmpty(percentText);
        return percent === null ? null : percent / FrontendSettings.percent;
    }
}
