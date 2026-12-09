#include "radiant/css/ast/abstract_syntax_tree.h"

#include "radiant/css/Token.h"
#include "radiant/css/ast/ast_node.h"
#include "radiant/css/types/Color.h"
#include "radiant/css/types/Float.h"
#include "radiant/css/types/Function.h"
#include "radiant/css/types/Integer.h"
#include "radiant/css/types/RuntimeFunction.h"
#include "radiant/css/types/String.h"
#include "radiant/css/types/Unit.h"
#include "radiant/util/logger/Logger.h"

#include <optional>
#include <queue>
#include <stack>
#include <utility>

namespace Radiant::StyleSheetParser {
	AbstractSyntaxTree::AbstractSyntaxTree(std::vector<Token> tokens) : AstNode(Token(TokenType::IDENTFIER, "root")) {
		AstNode* parent = this;
		for (int i = 0; i < tokens.size(); i++) {
			Token* token     = &tokens.at(i);
			Token* lookahead = i + 1 < tokens.size() ? &tokens.at(i + 1) : nullptr;

			switch (token->getType()) {
				case TokenType::BLOCK_OPEN:
					parent = parent->children.at(parent->children.size() - 1);
					break;
				case TokenType::PARAMETER_LIST_OPEN:
					parent = parent->children.at(parent->children.size() - 1);
					break;
				case TokenType::COLON:
					parent = parent->children.at(parent->children.size() - 1);
					break;
				case TokenType::BLOCK_CLOSE:
					parent = parent->parent;
					break;
				case TokenType::PARAMETER_LIST_CLOSE:
					parent = parent->parent;
					break;
				case TokenType::SEMI_COLON:
					parent = parent->parent;
					break;
				case TokenType::PARAMETER_LIST_SEPARATOR:
					// parent = parent->parent;
					break;
				case TokenType::IDENTFIER:
					if (lookahead == nullptr) {
						break;
					}

					switch (lookahead->getType()) {
						case TokenType::BLOCK_OPEN:
							parent->children.push_back(new AstNode{AstNodeType::SELECTOR, *token, parent});
							break;
						case TokenType::COLON:
							parent->children.push_back(new AstNode{AstNodeType::PROPERTY, *token, parent});
							break;
						case TokenType::PARAMETER_LIST_OPEN:
							parent->children.push_back(new AstNode{AstNodeType::FUNCTION, *token, parent});
							break;
						default:
							parent->children.push_back(new AstNode{AstNodeType::IDENTIFIER, *token, parent});
							break;
					}
					break;
				case TokenType::INTEGER:
					parent->children.push_back(new AstNode{AstNodeType::INTEGER, *token, parent});
					break;
				case TokenType::FLOAT:
					parent->children.push_back(new AstNode{AstNodeType::FLOAT, *token, parent});
					break;
				case TokenType::STRING:
					parent->children.push_back(new AstNode{AstNodeType::STRING, *token, parent});
					break;
				case TokenType::UNIT:
					parent->children.push_back(new AstNode{AstNodeType::UNIT, *token, parent});
					break;
				case TokenType::COLOR:
					parent->children.push_back(new AstNode{AstNodeType::COLOR, *token, parent});
					break;
				default:
					Logger::error("Unidentified token type.");
			}
		}
	}

	AbstractSyntaxTree::AbstractSyntaxTree(std::vector<AstNode*> children)
	    : AstNode(AstNodeType::ROOT, Token(TokenType::IDENTFIER, "root"), children) {}

	std::unordered_map<std::string, StyleSheet> AbstractSyntaxTree::toStyleSheets(
	    const std::unordered_map<std::string, std::shared_ptr<Types::RuntimeFunction>>& functionMap) {
		std::unordered_map<std::string, StyleSheet> stylesheets;

		// Level 1: selector blocks
		for (AstNode* node : this->children) {
			if (node->type == AstNodeType::SELECTOR) {
				StyleSheet stylesheet;

				// Level 2: properties
				for (AstNode* propertyNode : node->children) {
					if (propertyNode->type == AstNodeType::PROPERTY) {
						StyleSheetEntry styleSheetEntry(node->children.size());

						// Level 3: property values
						for (AstNode* valueNode : propertyNode->children) {
							std::optional<StyleSheetValue> value = this->valueOfNode(valueNode, functionMap);
							if (!value.has_value()) {
								Logger::warn("Could not interpret node value.");
								continue;
							}

							styleSheetEntry.add(value.value());
						}

						// Verify that the property has a corosponding enum mapped.
						std::string propertyName = propertyNode->token.getValue();
						if (!AbstractSyntaxTree::PROPERTY_MAP.contains(propertyName)) {
							Logger::warn("Could not map property: \"" + propertyName + "\"");
							continue;
						}

						stylesheet.add(PROPERTY_MAP.at(propertyName), styleSheetEntry);
					}
				}
				stylesheets[node->token.getValue()] = stylesheet;
			}
		}
		return stylesheets;
	}

	std::optional<StyleSheetValue> AbstractSyntaxTree::valueOfNode(
	    AstNode* node, const std::unordered_map<std::string, std::shared_ptr<Types::RuntimeFunction>>& functionMap) {
		std::string tokenValue = node->token.getValue();

		switch (node->type) {
			case AstNodeType::UNIT: {
				return StyleSheetValue::fromString<Types::Unit>(tokenValue);
			}
			case AstNodeType::FLOAT: {
				return StyleSheetValue::fromString<Types::Float>(tokenValue);
			}
			case AstNodeType::INTEGER: {
				return StyleSheetValue::fromString<Types::Integer>(tokenValue);
			}
			case AstNodeType::STRING: {
				return StyleSheetValue::fromString<Types::String>(tokenValue);
			}
			case AstNodeType::IDENTIFIER: {
				return StyleSheetValue::fromString<Types::String>(tokenValue);
			}
			case AstNodeType::COLOR: {
				return StyleSheetValue::fromString<Types::Color>(tokenValue);
			}
			case AstNodeType::FUNCTION: {
				std::vector<StyleSheetValue> parameters;
				for (int i = 0; i < node->children.size(); i++) {
					std::optional<StyleSheetValue> value = this->valueOfNode(node->children[i], functionMap);
					if (!value.has_value()) {
						Logger::warn("Could not interpret node value.");
						continue;
					}

					parameters.push_back(value.value());
				}

				return StyleSheetValue(Types::Function(tokenValue, functionMap.at(tokenValue), parameters));
			}
			default:
				Logger::error("Invalid Property Value: \"" + tokenValue + "\"");
				break;
		}
		return std::nullopt;
	}

	void AbstractSyntaxTree::display() {
		std::stack<std::pair<AstNode*, int>> nodes;
		nodes.push({this, -1});

		while (!nodes.empty()) {
			std::pair<AstNode*, int> entry = nodes.top();
			nodes.pop();

			std::string tabs;
			for (int i = 0; i < entry.second; i++) {
				tabs += "  ";
			}
			std::cout << tabs << entry.first->token.getValue() << "\n";

			for (AstNode* child : entry.first->children) {
				nodes.push({child, entry.second + 1});
			}
		}
	}

	std::ostream& operator<<(std::ostream& os, const AbstractSyntaxTree& obj) {
		std::queue<std::pair<const AstNode*, int>> nodes;
		nodes.push({&obj, -1});

		while (!nodes.empty()) {
			std::pair<const AstNode*, int> entry = nodes.front();
			nodes.pop();

			std::string tabs;
			for (int i = 0; i < entry.second; i++) {
				tabs += "  ";
			}
			os << tabs << (int)entry.first->type << ": " << entry.first->token.getValue() << "\n";

			for (AstNode* child : entry.first->children) {
				nodes.push({child, entry.second + 1});
			}
		}
		return os;
	}
} // namespace Radiant::StyleSheetParser
