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

    discountFactor(value) {
        return value.toFixed(FrontendSettings.discountFactorDecimals);
    }

    decimalFromPercent(percentText) {
        return Number(percentText) / FrontendSettings.percent;
    }
}
