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
                                     .oisRates = quotesFrom(input.at("oisRates"), "OIS rate"),
                                     .cdsSpreads = quotesFrom(input.at("cdsSpreads"), "CDS spread"),
                                     .contractTerms = contractTermsFrom(input.at("contractTerms")),
                                     .contracts = contractsFrom(input.at("contracts"))};
        return pricingInput;
    }

    std::string writeResult(const PricingResult& result) const {
        nlohmann::json output = {{"oisCurve", discountFactorsJson(result.oisCurve)},
                                 {"cdsCurve", defaultProbabilitiesJson(result.cdsCurve)},
                                 {"valuation", valuationJson(result.valuation)},
                                 {"cs01", sensitivityMatrixJson(result.cs01)},
                                 {"ir01", sensitivityMatrixJson(result.ir01)}};
        return output.dump();
    }

    std::string writeError(const std::exception& error) const {
        nlohmann::json errorJson = {{"error", error.what()}};
        return errorJson.dump();
    }

private:
    Date valuationDateFrom(const std::string& isoDate) const {
        if (isoDate.empty())
            throw std::invalid_argument("Enter a valuation date.");
        Date valuationDate = DateParser::parseISO(isoDate);
        return valuationDate;
    }

    std::vector<MarketQuote> quotesFrom(const nlohmann::json& quotes, const std::string& quoteName) const {
        std::vector<MarketQuote> marketQuotes;
        for (const nlohmann::json& quote : quotes)
            marketQuotes.push_back(quoteFrom(quote, quoteName));
        return marketQuotes;
    }

    MarketQuote quoteFrom(const nlohmann::json& quote, const std::string& quoteName) const {
        std::string tenor = quote.at("tenor").get<std::string>();
        MarketQuote marketQuote = {.tenor = tenor, .value = requiredNumber(quote.at("value"), quoteName + " " + tenor)};
        return marketQuote;
    }

    std::vector<CdsContract> contractsFrom(const nlohmann::json& contracts) const {
        std::vector<CdsContract> cdsContracts;
        for (const nlohmann::json& contract : contracts)
            cdsContracts.push_back(contractFrom(contract));
        return cdsContracts;
    }

    CdsContract contractFrom(const nlohmann::json& contract) const {
        std::string tenor = contract.at("tenor").get<std::string>();
        CdsContract cdsContract = {.tenor = tenor,
                                   .spread = requiredNumber(contract.at("spread"), "contract spread " + tenor)};
        return cdsContract;
    }

    ContractTerms contractTermsFrom(const nlohmann::json& terms) const {
        ContractTerms contractTerms = {.recoveryRate = requiredNumber(terms.at("recoveryRate"), "recovery rate"),
                                       .notional = requiredNumber(terms.at("notional"), "notional"),
                                       .side = protectionSideFrom(terms.at("side").get<std::string>()),
                                       .upfront = requiredNumber(terms.at("upfront"), "upfront")};
        if (contractTerms.recoveryRate < 0.0 || contractTerms.recoveryRate >= 1.0)
            throw std::invalid_argument("The recovery rate must be at least 0 % and below 100 %.");
        if (contractTerms.notional <= 0.0)
            throw std::invalid_argument("The notional must be greater than zero.");
        return contractTerms;
    }

    double requiredNumber(const nlohmann::json& field, const std::string& fieldName) const {
        if (field.is_null())
            throw std::invalid_argument("Enter a value for the " + fieldName + ".");
        double number = field.get<double>();
        return number;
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

    nlohmann::json sensitivityMatrixJson(const SensitivityMatrix& matrix) const {
        nlohmann::json contracts = nlohmann::json::array();
        for (const ContractSensitivity& contract : matrix.contracts)
            contracts.push_back(contractSensitivityJson(contract));
        nlohmann::json matrixJson = {{"pillars", matrix.pillars}, {"contracts", contracts}};
        return matrixJson;
    }

    nlohmann::json contractSensitivityJson(const ContractSensitivity& contract) const {
        nlohmann::json contractJson = {
            {"tenor", contract.tenor}, {"perPillar", contract.perPillar}, {"total", contract.total}};
        return contractJson;
    }

    std::string textOf(const Date& date) const {
        std::ostringstream text;
        text << io::iso_date(date);
        return text.str();
    }
};

}
