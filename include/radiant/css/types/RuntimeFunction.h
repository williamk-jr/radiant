#pragma once

#include "radiant/css/StyleSheetValue.h"

#include <functional>
#include <string>
#include <vector>

namespace Radiant::StyleSheetParser {
	namespace Types {
		class RuntimeFunction {
			public:
				RuntimeFunction();

				template <typename R, typename... Args>
				RuntimeFunction(R (*fn)(Args...));

				StyleSheetValue operator()(std::vector<StyleSheetValue>) const;

			private:
				std::function<StyleSheetValue(std::vector<StyleSheetValue>)> callable;
		};

		template <typename R, typename... Args>
		RuntimeFunction::RuntimeFunction(R (*fn)(Args...)) {
			this->callable = [fn](std::vector<StyleSheetValue> params) {
				return StyleSheetValue{[&]<std::size_t... Is>(std::index_sequence<Is...>) {
					return fn(params[Is].get<Args>().value()...);
				}(std::index_sequence_for<Args...>{})};
			};
		}

	} // namespace Types
} // namespace Radiant::StyleSheetParser
