#pragma once

#include <optional>
#include <string>

namespace Radiant::StyleSheetParser::Types {
	class Float {
		public:
			Float();
			Float(float value);

			operator float() const {
				return this->value;
			}

			static bool                 isFloat(const std::string& str);
			static std::optional<Float> fromString(const std::string& str);

		private:
			float value;
	};
} // namespace Radiant::StyleSheetParser::Types
