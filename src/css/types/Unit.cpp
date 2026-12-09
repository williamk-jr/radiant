#include "radiant/css/types/Unit.h"

#include "radiant/util/logger/Logger.h"
#include "radiant/util/string_util.h"

#include <charconv>
#include <optional>
#include <system_error>

namespace Radiant::StyleSheetParser::Types {
	Unit::Unit(float value, UnitType unit) : value(value), unit(unit) {}

	float Unit::getValue() {
		return this->value;
	}

	UnitType Unit::getUnit() {
		return this->unit;
	}

	Unit Unit::resolve(float referenceLength) {
		switch (this->unit) {
			case UnitType::PERCENTAGE:
				return Unit((this->value / 100) * referenceLength, UnitType::PIXEL);
			case UnitType::PIXEL:
				return *this;
		}
		return *this;
	}

	bool Unit::isUnit(const std::string& token) {
		int lastDigitIndex = string_util::findLastOf(token, string_util::isCharNumeric);
		if (lastDigitIndex == -1 || lastDigitIndex == token.size() - 1) {
			return false;
		}

		std::string number = token.substr(0, lastDigitIndex + 1);
		std::string unit   = token.substr(lastDigitIndex + 1, token.size());

		return string_util::isNumeric(number) && string_util::isAlphabetic(unit);
	}

	std::optional<Unit> Unit::fromString(const std::string& str) {
		int valueEnd = string_util::findLastOf(str, [](unsigned char c) { return string_util::isCharNumeric(c); });

		float                  value  = 0.0;
		std::from_chars_result result = std::from_chars(str.data(), str.data() + valueEnd + 1, value);

		if (result.ec != std::errc()) {
			return std::nullopt;
		}

		std::string stringUnit(str.substr(valueEnd + 1, str.size()));
		auto        unitIterator = Unit::UNIT_MAP.find(stringUnit);

		if (unitIterator == Unit::UNIT_MAP.end()) {
			Logger::error("Unit of type \"" + stringUnit + "\" could not be found.");
		}

		return {{value, unitIterator->second}};
	}
} // namespace Radiant::StyleSheetParser::Types
