
#pragma once
#include "radiant/css/StyleSheet.h"
#include "radiant/css/StyleSheetValue.h"
#include "radiant/css/Token.h"
#include "radiant/css/ast/ast_node.h"
#include "radiant/css/types/Function.h"
#include "radiant/css/types/RuntimeFunction.h"

#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace Radiant::StyleSheetParser {
	class Parser {
		public:
			Parser();

			std::unordered_map<std::string, StyleSheet> getStyleSheets(std::filesystem::path path);

			std::vector<Token> tokenize(std::filesystem::path file);

			std::vector<Token> tokenize(std::string contents);

			static std::string tokenTypeToString(TokenType tokenType);

			template <typename R, typename... Args>
			void registerFunction(std::string name, R (*fn)(Args...)) {
				Parser::FUNCTION_MAP[name] = std::make_shared<Types::RuntimeFunction>(fn);
			}

		private:
			inline static std::unordered_map<std::string, std::shared_ptr<Types::RuntimeFunction>> FUNCTION_MAP;

			TokenType       identifyToken(std::string token);
			StyleSheetValue getValue(AstNode* value);
			void            addToken(std::vector<Token>& tokenList, std::string token);

			bool isString(const std::string& token);
			bool isUnit(const std::string& token);
			bool isIdentifier(const std::string& token);
	};
} // namespace Radiant::StyleSheetParser
