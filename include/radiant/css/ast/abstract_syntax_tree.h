#pragma once
#include "radiant/css/StyleSheet.h"
#include "radiant/css/StyleSheetFunctions.h"
#include "radiant/css/StyleSheetProperty.h"
#include "radiant/css/StyleSheetValue.h"
#include "radiant/css/Token.h"
#include "radiant/css/ast/ast_node.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace Radiant::StyleSheetParser {
	struct AstLocation {
			AstNode* parent = nullptr;
			int      index  = 0;
	};

	class AbstractSyntaxTree : public AstNode {
		public:
			AbstractSyntaxTree(std::vector<Token> tokens);

			AbstractSyntaxTree(std::vector<AstNode*> children);

			std::unordered_map<std::string, StyleSheet>
			toStyleSheets(const std::unordered_map<std::string, std::shared_ptr<Types::RuntimeFunction>>& functionMap);

			void display();

		private:
			StyleSheetValue
			valueOfNode(AstNode*                                                                        node,
			            const std::unordered_map<std::string, std::shared_ptr<Types::RuntimeFunction>>& functionMap);

			inline static const std::unordered_map<std::string, StyleSheetProperty> PROPERTY_MAP{
			    {"width", StyleSheetProperty::WIDTH},
			    {"height", StyleSheetProperty::HEIGHT},
			    {"left", StyleSheetProperty::LEFT},
			    {"right", StyleSheetProperty::RIGHT},
			    {"top", StyleSheetProperty::TOP},
			    {"bottom", StyleSheetProperty::BOTTOM},
			    {"color", StyleSheetProperty::COLOR},
			    {"background-color", StyleSheetProperty::BACKGROUND_COLOR},
			    {"margin", StyleSheetProperty::MARGIN},
			    {"margin-left", StyleSheetProperty::MARGIN_LEFT},
			    {"margin-right", StyleSheetProperty::MARGIN_RIGHT},
			    {"margin-top", StyleSheetProperty::MARGIN_TOP},
			    {"margin-bottom", StyleSheetProperty::MARGIN_BOTTOM},
			};
	};

	std::ostream& operator<<(std::ostream& os, const AbstractSyntaxTree& obj);
} // namespace Radiant::StyleSheetParser
