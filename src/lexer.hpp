/**
 * @file lexer.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Contains the lexer.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <iostream>
#include <stdint.h>
#include <string>
#include <vector>

#include "error.hpp"
#include "token.hpp"

/**
 * @brief Contains the lexer functions and classes.
 * Performs lexical analysis on a file and returns
 * tokens with types.
 */
namespace lexer {
    
    char const* unknown_token_exception = "encountered unknown token while lexing file";

    /**
     * @brief Checks if a given character is in a character set
     * 
     * @param characters Character set to check in
     * @param character Character to search 
     * @return true If the character exists
     * @return false If the character doesn't exist
     */
    bool contains_character(std::string characters, char character) {
        for (auto value : characters) {
            if (value == character) {
                return true;
            }
        }

        return false;
    }

    /**
     * @brief Splits each line into a list of tokens
     * 
     * @param line Line to be tokenized
     * @param number The line number of tokens
     * @return std::vector<token::token>
     */
    std::vector<token::token> tokenize(std::string line, int number) {
        std::vector<token::token> tokens;

        auto buffer = token::token();

        for (uint64_t position = 0; position < line.length(); position++) {

            char current = line[position];

            // Tries to peek next token, otherwise returns blank.
            auto peek = [&]() {
                if ((position + 1) < line.length()) {
                    return line[position + 1];
                }
                return (char) 0;
            };

            // Flushes the token if it is not blank.
            auto flush_buffer = [&]() {
                if (buffer.type != token::category::none) {
                    tokens.push_back(buffer);
                }
                buffer = token::token("", token::category::none, position, number);
            };

            // Flushes an operator and also checks if next
            // character is also an operator.
            auto flush_operator = [&]() {
                std::string operation(1, current);

                if (contains_character(token::operator_symbols, peek())) {
                    operation += peek();
                    position += 1;
                }
                tokens.push_back(token::token(operation,
                 token::category::operators, position, number));
            };

            // Flushes current punctuator.
            auto flush_punctuator = [&]() {
                std::string punctuator(1, current);
                tokens.push_back(token::token(punctuator,
                     token::category::punctuator, position, number));
            };

            // Determines current character type.
            auto character_type = [&]() {

                if (contains_character(token::identifier_characters, current)) {
                    return token::category::identifier;
                    
                } else if (contains_character(token::operator_symbols, current)) {
                    return token::category::operators;

                } else if (contains_character(token::punctuator_symbols, current)) {
                    return token::category::punctuator;

                } else if (contains_character(token::numeric_characters, current)) {
                    return token::category::numeric; 
                }

                return token::category::none;
            };

            // Break loop if it contains comment character.
            if (current == '#') {
                break;
            }

            // Checks if current character is interpolator.
            if (contains_character(token::interpolators, current)) {
                if (buffer.type != token::category::string) {
                    flush_buffer();
                    buffer.type = token::category::string;
                } else {
                    flush_buffer();
                }
                continue;
            }

            // Appends string if interpolating.
            if (buffer.type == token::category::string) {
                buffer.name += current;
                continue;
            }

            // Skip whitespace.
            if (contains_character(token::whitespace, current)) {
                flush_buffer();
                continue;
            }

            //
            switch (character_type()) {
                case token::category::identifier:
                    if (buffer.type == token::category::numeric) {
                        flush_buffer();
                    }
                    buffer.type = token::category::identifier;
                    buffer.name += current;
                    break;

                case token::category::operators:
                    flush_buffer();
                    flush_operator();
                    break;

                case token::category::punctuator:
                    flush_buffer();
                    flush_punctuator();
                    break;

                case token::category::numeric:
                    buffer.name += current;
                    if (buffer.type != token::category::identifier &&
                        buffer.type != token::category::numeric) {
                        buffer.type = token::category::numeric;
                    }
                    break;

                default:
                    throw error::position(unknown_token_exception, position, number);
            }
        }

        // Flush remaining tokens.
        if (buffer.type != token::category::none && buffer.name != "") {
            tokens.push_back(buffer);
        }

        return tokens;
    }

    /**
     * @brief Parses tokens further.
     * 
     * @param line The line to be parsed
     * @param number The line number in the file
     * @return std::vector<token> The list of tokens
     */
    std::vector<token::token> parse(std::string line, int number) {
        std::vector<token::token> parsed;
        auto tokens = tokenize(line, number);

        for (uint64_t index = 0; index < tokens.size(); index++) {

            auto peek = [&]() {
                auto type = token::category::none;
                if(index + 1 < tokens.size()) {
                    return tokens[index + 1];
                }
                return token::token("", type, -1, number);
            };

            auto current = tokens[index];
            if (current.type == token::category::identifier) {
                if (current.name == token::keyword_let || 
                    current.name == token::keyword_if || 
                    current.name == token::keyword_else || 
                    current.name == token::keyword_while) {

                    if (current.name == token::keyword_else && peek().name == token::keyword_if) {
                        current.name = token::keyword_else_if;
                        index += 1;
                    }
                    
                    current.type = token::category::keywords;
                }
            }
            parsed.push_back(current);
        }

        return parsed;
    }

    /**
     * @brief Prints all the details of a token.
     * 
     * @param tokens 
     */
    void debug_output_tokens(std::vector<token::token> tokens) {
        for (auto token : tokens) {
            std::cout << "'" << token.name << "', " << token.position << ", " << token.line << ", ";
            
            switch(token.type) {
                case token::category::keywords:
                    std::cout << "keyword";
                    break;
                case token::category::identifier:
                    std::cout << "identifier";
                    break;
                case token::category::operators:
                    std::cout << "operator";
                    break;
                case token::category::punctuator:
                    std::cout << "punctuator";
                    break;
                case token::category::numeric:
                    std::cout << "numeric";
                    break;
                case token::category::string:
                    std::cout << "string";
                    break;
                case token::category::none:
                    std::cout << "none";
                    break;
                default:
                    std::cout << "unknown";
                    break;
            }

            std::cout << std::endl;
        }
    }
}