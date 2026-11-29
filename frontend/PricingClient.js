class PricingClient {
    async price(pricingInput) {
        const response = await fetch(FrontendSettings.pricingPath, {
            method: "POST",
            body: JSON.stringify(pricingInput),
        });
        const body = await response.json();
        if (!response.ok)
            throw new Error(body.error);
        return body;
    }
}
