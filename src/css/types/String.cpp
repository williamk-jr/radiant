#include "radiant/css/types/String.h"

#include "radiant/util/string_util.h"

#include <optional>

namespace Radiant::StyleSheetParser::Types {
	String::String() {}

	String::String(std::string str) : value(str) {}

	bool String::isString(const std::string& token) {
		return (string_util::startsWith(token, "\"") && string_util::endsWith(token, "\""))
		    || string_util::startsWith(token, "\'") && string_util::endsWith(token, "\'");
	}

	std::optional<String> String::fromString(const std::string& str) {
		if (!String::isString(str)) {
			return std::nullopt;
		}

		return {str.substr(1, str.size() - 1)};
	}
} // namespace Radiant::StyleSheetParser::Types
