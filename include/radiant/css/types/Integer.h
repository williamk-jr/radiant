#pragma once

#include <cstdint>
#include <optional>
#include <string>

namespace Radiant::StyleSheetParser::Types {
	class Integer {
		public:
			Integer();
			Integer(int32_t value);

			operator int32_t() const {
				return this->value;
			}

			static std::optional<Integer> fromString(const std::string& str);

		private:
			int32_t value;
	};
} // namespace Radiant::StyleSheetParser::Types
