#pragma once

#include <string>
#include <vector>

namespace Radiant::StyleSheetParser {
	class StyleSheetValue;

	namespace Types {
		class RuntimeFunction;

		class Function {
			public:
				/*TODO: find safer way to handle circular import. */
				Function(std::string name, const RuntimeFunction* function, std::vector<StyleSheetValue> parameters);

				StyleSheetValue resolve(float referenceLength);

			private:
				std::string                  name;
				const RuntimeFunction*       function;
				std::vector<StyleSheetValue> parameters;
		};
	} // namespace Types
} // namespace Radiant::StyleSheetParser
