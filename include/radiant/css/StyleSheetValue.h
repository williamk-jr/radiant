#pragma once

#include "radiant/css/types/Color.h"
#include "radiant/css/types/Float.h"
#include "radiant/css/types/Function.h"
#include "radiant/css/types/Integer.h"
#include "radiant/css/types/String.h"
#include "radiant/css/types/StyleSheetTypes.h"
#include "radiant/css/types/Unit.h"

#include <optional>
#include <string>
#include <type_traits>
#include <variant>

namespace Radiant::StyleSheetParser {
	typedef std::variant<Types::String, Types::Function, Types::Integer, Types::Float, Types::Unit, Types::Color>
	    StyleSheetVariant;

	class StyleSheetValue {
		public:
			StyleSheetValue(StyleSheetVariant value);

			template <Types::StyleSheetType T>
			auto get() {
				T* unit = std::get_if<T>(&value);
				return unit == nullptr ? std::nullopt : std::optional<T>{*unit};
			}

			template <Types::StyleSheetType T>
			bool isType() {
				return std::holds_alternative<T>(this->value);
			}

			template <Types::StyleSheetType T>
			static std::optional<StyleSheetValue> fromString(std::string strValue) {
				if constexpr (std::is_same_v<T, Types::Unit>) {
					std::optional<Types::Unit> value = Types::Unit::fromString(strValue);
					return StyleSheetValue::verify<Types::Unit>(value);
				} else if constexpr (std::is_same_v<T, Types::Color>) {
					std::optional<Types::Color> value = Types::Color::fromString(strValue);
					return StyleSheetValue::verify<Types::Color>(value);
				} else if constexpr (std::is_same_v<T, Types::Integer>) {
					std::optional<Types::Integer> value = Types::Integer::fromString(strValue);
					return StyleSheetValue::verify<Types::Integer>(value);
				} else if constexpr (std::is_same_v<T, Types::Float>) {
					std::optional<Types::Float> value = Types::Float::fromString(strValue);
					return StyleSheetValue::verify<Types::Float>(value);
				} else if constexpr (std::is_same_v<T, Types::String>) {
					std::optional<Types::String> value = Types::String::fromString(strValue);
					return StyleSheetValue::verify<Types::String>(value);
				}
				return std::nullopt;
			}

			template <Types::StyleSheetType T>
			static std::optional<StyleSheetValue> verify(std::optional<T> value) {
				if (!value.has_value()) {
					return std::nullopt;
				}
				return StyleSheetValue{value.value()};
			}

		private:
			StyleSheetVariant value;
	};
} // namespace Radiant::StyleSheetParser
