#include "common/configuration/config_constants.hpp"
#include "helper_tool/ini_helper.hpp"
#include "idms/config.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {
    void require(bool condition, const std::string& message) {
        if (!condition) {
            throw std::runtime_error(message);
        }
    }
}

/**
 * Checks INI parsing, typed lookups, and missing or invalid values.
 * The test verifies that the INI helper correctly parses configuration data, retrieves typed values,
 * and handles missing or invalid entries appropriately.
 * It also checks that the configuration loading process correctly identifies missing sections and throws exceptions as expected.
 */
int main() {
    try {
        Logger logger;
        const DefHelper::ConfigMap data = {
            {SECTION_NAME_IDENTITY, {
                {"numericValue", "42"},
                {"invalidNumericValue", "42tail"},
                {"emptyValue", ""}
            }}
        };

        const DefHelper::ConfigMap parsed = IniHelper::fromBuffer(
            "[IDENTITY]; first=one, second=two\nthird=three\r\n[LOG],log_minimum_config=INFO");
        require(parsed.at("IDENTITY").at("first") == "one" &&
                parsed.at("IDENTITY").at("second") == "two" &&
                parsed.at("IDENTITY").at("third") == "three" &&
                parsed.at("LOG").at("log_minimum_config") == "INFO",
                "INI parser should accept semicolon, comma, and newline separators");

        require(IniHelper::getValue<int>(data, SECTION_NAME_IDENTITY, "numericValue", logger) == 42,
                "Typed INI conversion failed");
        require(IniHelper::getStringValue(data, SECTION_NAME_IDENTITY, "emptyValue", logger).empty(),
                "Empty INI value should remain empty");
        require(IniHelper::getStringValue(data, SECTION_NAME_IDENTITY, "missingValue", logger).empty(),
                "Missing string lookup should return an empty string");

        bool missingValueThrew = false;
        try {
            IniHelper::getValue<int>(data, SECTION_NAME_IDENTITY, "missingValue", logger);
        } catch (const std::out_of_range&) {
            missingValueThrew = true;
        }
        require(missingValueThrew, "Typed lookup should reject a missing key");

        bool invalidNumberThrew = false;
        try {
            IniHelper::getValue<int>(data, SECTION_NAME_IDENTITY, "invalidNumericValue", logger);
        } catch (const std::invalid_argument&) {
            invalidNumberThrew = true;
        }
        require(invalidNumberThrew, "Typed lookup should reject trailing non-numeric characters");

        idms::Config config(logger);
        bool missingSectionThrew = false;
        try {
            config.loadFromIniData({{"OTHER", {}}}, SECTION_NAME_IDENTITY);
        } catch (const std::runtime_error&) {
            missingSectionThrew = true;
        }
        require(missingSectionThrew, "Configuration loading should reject a missing section");

        std::cout << "INI helper tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "INI helper test failed: " << error.what() << '\n';
        return 1;
    }
}
