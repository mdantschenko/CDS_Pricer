#pragma once
#include "PricingData.hpp"
#include <nlohmann/json.hpp>

namespace cds {

using namespace QuantLib;

class PricingJson {
public:
    PricingInput readInput(const std::string& body) const {
        nlohmann::json input = nlohmann::json::parse(body);
        Date valuationDate = valuationDateFrom(input.at("valuationDate").get<std::string>());
        PricingInput pricingInput = {.valuationDate = valuationDate,
                                     .oisRates = quotesFrom(input.at("oisRates")),
                                     .cdsSpreads = quotesFrom(input.at("cdsSpreads")),
                                     .contractTerms = contractTermsFrom(input.at("contractTerms")),
                                     .contracts = contractsFrom(input.at("contracts"))};
        return pricingInput;
    }

    std::string writeResult(const PricingResult& result) const {
        nlohmann::json output = {{"oisCurve", discountFactorsJson(result.oisCurve)},
                                 {"cdsCurve", defaultProbabilitiesJson(result.cdsCurve)},
                                 {"valuation", valuationJson(result.valuation)}};
        return output.dump();
    }

    std::string writeError(const std::exception& error) const {
        nlohmann::json errorJson = {{"error", error.what()}};
        return errorJson.dump();
    }

private:
    Date valuationDateFrom(const std::string& isoDate) const {
        try {
            Date valuationDate = DateParser::parseISO(isoDate);
            return valuationDate;
        } catch (const std::exception&) {
            throw std::invalid_argument("valuation date must be a date like 2026-03-02, not '" + isoDate + "'");
        }
    }

    std::vector<MarketQuote> quotesFrom(const nlohmann::json& quotes) const {
        std::vector<MarketQuote> marketQuotes;
        for (const nlohmann::json& quote : quotes)
            marketQuotes.push_back(quoteFrom(quote));
        return marketQuotes;
    }

    MarketQuote quoteFrom(const nlohmann::json& quote) const {
        MarketQuote marketQuote = {.tenor = quote.at("tenor").get<std::string>(),
                                   .value = quote.at("value").get<double>()};
        return marketQuote;
    }

    std::vector<CdsContract> contractsFrom(const nlohmann::json& contracts) const {
        std::vector<CdsContract> cdsContracts;
        for (const nlohmann::json& contract : contracts)
            cdsContracts.push_back(contractFrom(contract));
        return cdsContracts;
    }

    CdsContract contractFrom(const nlohmann::json& contract) const {
        CdsContract cdsContract = {.tenor = contract.at("tenor").get<std::string>(),
                                   .spread = contract.at("spread").get<double>()};
        return cdsContract;
    }

    ContractTerms contractTermsFrom(const nlohmann::json& terms) const {
        ContractTerms contractTerms = {.recoveryRate = terms.at("recoveryRate").get<double>(),
                                       .notional = terms.at("notional").get<double>(),
                                       .side = protectionSideFrom(terms.at("side").get<std::string>()),
                                       .upfront = terms.at("upfront").get<double>()};
        return contractTerms;
    }

    Protection::Side protectionSideFrom(const std::string& side) const {
        if (side == "BUYER")
            return Protection::Buyer;
        if (side == "SELLER")
            return Protection::Seller;
        throw std::invalid_argument("side must be BUYER or SELLER, not " + side);
    }

    nlohmann::json discountFactorsJson(const std::vector<DiscountPoint>& points) const {
        nlohmann::json list = nlohmann::json::array();
        for (const DiscountPoint& point : points)
            list.push_back(discountPointJson(point));
        return list;
    }

    nlohmann::json defaultProbabilitiesJson(const std::vector<DefaultProbabilityPoint>& points) const {
        nlohmann::json list = nlohmann::json::array();
        for (const DefaultProbabilityPoint& point : points)
            list.push_back(defaultProbabilityPointJson(point));
        return list;
    }

    nlohmann::json valuationJson(const std::vector<CdsValue>& values) const {
        nlohmann::json list = nlohmann::json::array();
        for (const CdsValue& value : values)
            list.push_back(cdsValueJson(value));
        return list;
    }

    nlohmann::json expectedCashFlowsJson(const std::vector<ExpectedCashFlow>& cashFlows) const {
        nlohmann::json list = nlohmann::json::array();
        for (const ExpectedCashFlow& cashFlow : cashFlows)
            list.push_back(expectedCashFlowJson(cashFlow));
        return list;
    }

    nlohmann::json expectedCashFlowJson(const ExpectedCashFlow& cashFlow) const {
        nlohmann::json cashFlowJson = {{"date", textOf(cashFlow.date)},
                                       {"premium", cashFlow.premium},
                                       {"protection", cashFlow.protection},
                                       {"cumulativeValue", cashFlow.cumulativeValue}};
        return cashFlowJson;
    }

    nlohmann::json discountPointJson(const DiscountPoint& point) const {
        nlohmann::json pointJson = {{"date", textOf(point.date)}, {"discountFactor", point.discountFactor}};
        return pointJson;
    }

    nlohmann::json defaultProbabilityPointJson(const DefaultProbabilityPoint& point) const {
        nlohmann::json pointJson = {
            {"date", textOf(point.date)},
            {"survivalProbability", point.survivalProbability},
            {"defaultProbability", point.defaultProbability},
            {"defaultProbabilitySincePreviousDate", point.defaultProbabilitySincePreviousDate}};
        return pointJson;
    }

    nlohmann::json cdsValueJson(const CdsValue& value) const {
        nlohmann::json valueJson = {{"tenor", value.tenor},
                                    {"contractSpread", value.contractSpread},
                                    {"marketValue", value.marketValue},
                                    {"premiumLeg", value.premiumLeg},
                                    {"protectionLeg", value.protectionLeg},
                                    {"fairSpread", value.fairSpread},
                                    {"fairUpfront", value.fairUpfront},
                                    {"expectedCashFlows", expectedCashFlowsJson(value.expectedCashFlows)}};
        return valueJson;
    }

    std::string textOf(const Date& date) const {
        std::ostringstream text;
        text << io::iso_date(date);
        return text.str();
    }
};

}
