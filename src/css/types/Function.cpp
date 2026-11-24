#include "radiant/css/types/Function.h"

#include "radiant/css/StyleSheetValue.h"
#include "radiant/css/types/RuntimeFunction.h"

namespace Radiant::StyleSheetParser::Types {
	Function::Function(std::string name, const RuntimeFunction* function, std::vector<StyleSheetValue> parameters)
	    : name(name), function(function), parameters(parameters) {}

	StyleSheetValue Function::resolve(float referenceLength) {
		std::vector<StyleSheetValue> resolvedParameters;

		for (int i = 0; i < parameters.size(); i++) {
			if (this->parameters[i].isType<Types::Function>()) {
				std::optional<Function> func = this->parameters[i].get<Types::Function>();
				resolvedParameters.push_back(func.value().resolve(referenceLength));
			} else {
				resolvedParameters.push_back(this->parameters[i]);
			}
		}

		return (*this->function)(resolvedParameters);
	}
} // namespace Radiant::StyleSheetParser::Types
