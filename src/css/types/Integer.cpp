#include "radiant/css/types/Integer.h"

#include <charconv>

namespace Radiant::StyleSheetParser::Types {
	Integer::Integer() : value(0) {}

	Integer::Integer(int32_t value) : value(value) {}

	Integer Integer::fromString(const std::string& str) {
		int32_t                integer = 0;
		std::from_chars_result result  = std::from_chars(str.data(), str.data() + str.size(), integer);
		return integer;
	}
} // namespace Radiant::StyleSheetParser::Types
