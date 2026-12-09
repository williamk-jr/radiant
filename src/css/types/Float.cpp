#include "radiant/css/types/Float.h"

#include "radiant/util/string_util.h"

#include <charconv>
#include <optional>
#include <system_error>

namespace Radiant::StyleSheetParser::Types {
	Float::Float() : value(0.0f) {}

	Float::Float(float value) : value(value) {}

	bool Float::isFloat(const std::string& str) {
		return string_util::isFloat(str);
	}

	std::optional<Float> Float::fromString(const std::string& str) {
		float                  floatingPoint = 0.0;
		std::from_chars_result result        = std::from_chars(str.data(), str.data() + str.size(), floatingPoint);
		if (result.ec != std::errc()) {
			return std::nullopt;
		}
		return floatingPoint;
	}
} // namespace Radiant::StyleSheetParser::Types
