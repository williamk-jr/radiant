#include "radiant/css/types/Float.h"

#include <charconv>

namespace Radiant::StyleSheetParser::Types {
	Float::Float() : value(0.0f) {}

	Float::Float(float value) : value(value) {}

	Float Float::fromString(const std::string& str) {
		float                  floatingPoint = 0.0;
		std::from_chars_result result        = std::from_chars(str.data(), str.data() + str.size(), floatingPoint);
		return floatingPoint;
	}
} // namespace Radiant::StyleSheetParser::Types
