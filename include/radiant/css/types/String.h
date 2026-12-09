#pragma once

#include <optional>
#include <string>

namespace Radiant::StyleSheetParser::Types {
	class String {
		public:
			String();
			String(std::string str);

			static bool                  isString(const std::string& str);
			static std::optional<String> fromString(const std::string& str);

		private:
			std::string value;
	};
} // namespace Radiant::StyleSheetParser::Types
