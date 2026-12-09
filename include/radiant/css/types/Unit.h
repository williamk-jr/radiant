#pragma once
#include <optional>
#include <string>
#include <unordered_map>

namespace Radiant::StyleSheetParser::Types {
	enum class UnitType { PIXEL, PERCENTAGE };

	class Unit {
		public:
			Unit(float value, UnitType unit);

			float getValue();

			UnitType getUnit();

			Unit resolve(float referenceLength);

			static std::optional<Unit> fromString(const std::string& str);

			static bool isUnit(const std::string& str);

		private:
			float    value;
			UnitType unit;

			inline static const std::unordered_map<std::string, UnitType> UNIT_MAP{{"%", UnitType::PERCENTAGE},
			                                                                       {"px", UnitType::PIXEL}};
	};
} // namespace Radiant::StyleSheetParser::Types
