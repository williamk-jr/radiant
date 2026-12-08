#pragma once

#include <memory>
#include <string>
#include <vector>

/* Store function type as outline.
 *
 *
 *
 *
 *
 * */

namespace Radiant::StyleSheetParser {
	class StyleSheetValue;

	namespace Types {
		class RuntimeFunction;

		class Function {
			public:
				/*TODO: find safer way to handle circular import. */
				Function(std::string                            name,
				         const std::shared_ptr<RuntimeFunction> function,
				         std::vector<StyleSheetValue>           parameters);

				StyleSheetValue resolve(float referenceLength);

			private:
				std::string                      name;
				std::shared_ptr<RuntimeFunction> callable;
				std::vector<StyleSheetValue>     parameters;
		};
	} // namespace Types
} // namespace Radiant::StyleSheetParser
