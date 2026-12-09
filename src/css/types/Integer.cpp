#include "radiant/css/types/Integer.h"

#include "radiant/util/string_util.h"

#include <charconv>
#include <optional>
#include <system_error>

namespace Radiant::StyleSheetParser::Types {
	Integer::Integer() : value(0) {}

	Integer::Integer(int32_t value) : value(value) {}

	bool Integer::isInteger(const std::string& str) {
		return string_util::isInteger(str);
	}

	std::optional<Integer> Integer::fromString(const std::string& str) {
		int32_t                integer = 0;
		std::from_chars_result result  = std::from_chars(str.data(), str.data() + str.size(), integer);
		if (result.ec != std::errc()) {
			return std::nullopt;
		}
		return integer;
	}
} // namespace Radiant::StyleSheetParser::Types
