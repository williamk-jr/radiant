#include "radiant/css/types/Integer.h"

#include <charconv>
#include <optional>
#include <system_error>

namespace Radiant::StyleSheetParser::Types {
	Integer::Integer() : value(0) {}

	Integer::Integer(int32_t value) : value(value) {}

	std::optional<Integer> Integer::fromString(const std::string& str) {
		int32_t                integer = 0;
		std::from_chars_result result  = std::from_chars(str.data(), str.data() + str.size(), integer);
		if (result.ec != std::errc()) {
			return std::nullopt;
		}
		return integer;
	}
} // namespace Radiant::StyleSheetParser::Types
