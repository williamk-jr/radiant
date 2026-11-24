#include "radiant/css/types/RuntimeFunction.h"

namespace Radiant::StyleSheetParser::Types {
	RuntimeFunction::RuntimeFunction() {}

	StyleSheetValue RuntimeFunction::operator()(std::vector<StyleSheetValue> params) const {
		return this->callable(params);
	}
} // namespace Radiant::StyleSheetParser::Types
