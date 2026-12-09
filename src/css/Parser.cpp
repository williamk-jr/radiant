#include "radiant/css/Parser.h"

#include "radiant/css/StyleSheet.h"
#include "radiant/css/StyleSheetFunctions.h"
#include "radiant/css/Token.h"
#include "radiant/css/ast/abstract_syntax_tree.h"
#include "radiant/css/types/Color.h"
#include "radiant/css/types/Float.h"
#include "radiant/css/types/Integer.h"
#include "radiant/css/types/String.h"
#include "radiant/css/types/Unit.h"
#include "radiant/util/string_util.h"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace Radiant::StyleSheetParser {
	Parser::Parser() {
		this->registerFunction("rgb", &Functions::rgb);
		this->registerFunction("rgba", &Functions::rgba);
	}

	std::unordered_map<std::string, StyleSheet> Parser::parseStyleSheet(std::filesystem::path path) {
		if (!std::filesystem::exists(path)) {
			std::cout << "Invalid Path: " << std::filesystem::absolute(path) << "\n";
		}

		std::ifstream      stream(path);
		std::vector<Token> tokens;

		std::string line;
		std::string fileContents;
		while (std::getline(stream, line)) {
			fileContents += line;
		}
		stream.close();

		return this->parseStyleSheet(fileContents);
	}

	std::unordered_map<std::string, StyleSheet> Parser::parseStyleSheet(const std::string& stylesheet) {
		std::vector<Token> tokens = this->tokenize(stylesheet);
		AbstractSyntaxTree abstractSyntaxTree(tokens);
		abstractSyntaxTree.display();

		return abstractSyntaxTree.toStyleSheets(Parser::FUNCTION_MAP);
	}

	std::vector<Token> Parser::tokenize(std::string contents) {
		std::vector<Token> tokens;

		std::string currentToken;
		bool        isString = false;
		for (int i = 0; i < contents.size(); i++) {
			char currentChar = contents.at(i);

			// Ignore whitespace & newlines
			if ((std::isblank(currentChar) && currentChar != ' ') || currentChar == '\n') {
				continue;
			}

			if (isString) {
				currentToken += currentChar;
				if (currentChar == '"') {
					this->addToken(tokens, currentToken);
					currentToken = "";
					isString     = false;
				}
				continue;
			}

			// Check delimiters
			switch (currentChar) {
				case '"':
					if (contents.at(i - 1) != '\\') {
						this->addToken(tokens, currentToken);
						currentToken = "";
						currentToken += '"';
						isString = true;
					}
					break;
				case ' ':
					if (!currentToken.empty()) {
						this->addToken(tokens, currentToken);
						currentToken = "";
					}
					break;

				case '{':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::BLOCK_OPEN, "{"));
					currentToken = "";
					break;

				case '}':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::BLOCK_CLOSE, "}"));
					currentToken = "";
					break;

				case '(':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::PARAMETER_LIST_OPEN, "("));
					currentToken = "";
					break;

				case ')':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::PARAMETER_LIST_CLOSE, ")"));
					currentToken = "";
					break;

				case ',':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::PARAMETER_LIST_SEPARATOR, ","));
					currentToken = "";
					break;

				case ':':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::COLON, ":"));
					currentToken = "";
					break;

				case ';':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::SEMI_COLON, ";"));
					currentToken = "";
					break;

				case '[':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::BLOCK_CLOSE, "}"));
					currentToken = "";
					break;

				case ']':
					this->addToken(tokens, currentToken);
					tokens.push_back(Token(TokenType::BLOCK_CLOSE, "}"));
					currentToken = "";
					break;

				default:
					currentToken += currentChar;
			}
		}

		return tokens;
	};

	std::string tokenTypeToString(TokenType tokenType) {
		switch (tokenType) {
			case TokenType::BLOCK_OPEN:
				return "BLOCK_OPEN";
			case TokenType::BLOCK_CLOSE:
				return "BLOCK_CLOSE";
			case TokenType::COLON:
				return "COLON";
			case TokenType::SEMI_COLON:
				return "SEMI_COLON";
			case TokenType::IDENTFIER:
				return "IDENTIFIER";
			case TokenType::STRING:
				return "STRING";
			case TokenType::INTEGER:
				return "INTEGER";
			case TokenType::FLOAT:
				return "FLOAT";
			case TokenType::UNIT:
				return "UNIT";
			case TokenType::COLOR:
				return "COLOR";
			case TokenType::PARAMETER_LIST_OPEN:
				return "PARAMETER_LIST_OPEN";
			case TokenType::PARAMETER_LIST_CLOSE:
				return "PARAMETER_LIST_CLOSE";
			case TokenType::PARAMETER_LIST_SEPARATOR:
				return "PARAMETER_LIST_SEPARATOR";
			case TokenType::INVALID:
				return "INVALID";
			default:
				throw std::invalid_argument("Unknown TokenType");
		}
	}

	TokenType Parser::identifyToken(std::string token) {
		if (Types::String::isString(token)) {
			return TokenType::STRING;
		} else if (Types::Unit::isUnit(token)) {
			return TokenType::UNIT;
		} else if (Types::Color::isColor(token)) {
			return TokenType::COLOR;
		} else if (Types::Float::isFloat(token)) {
			return TokenType::FLOAT;
		} else if (Types::Integer::isInteger(token)) {
			return TokenType::INTEGER;
		} else if (this->isIdentifier(token)) {
			return TokenType::IDENTFIER;
		}
		return TokenType::INVALID;
	}

	void Parser::addToken(std::vector<Token>& tokens, std::string token) {
		if (token.empty()) {
			return;
		}

		tokens.push_back(Token(this->identifyToken(token), token));
	}

	bool Parser::isIdentifier(const std::string& token) {
		return !string_util::isCharNumeric(token.at(0)) && string_util::containsOnly(token, [](unsigned char c) {
			return string_util::isCharAlphanumeric(c) || c == '-';
		});
	}
} // namespace Radiant::StyleSheetParser
