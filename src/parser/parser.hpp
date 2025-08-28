/**
 * @file parser.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Parses blocks.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <stdint.h>
#include <vector>
#include <memory>

#include "../ast/statements.hpp"
#include "statements.hpp"
#include "expression.hpp"

/**
 * @brief Contains the parsing functions.
 * Parses the tokens into statements and
 * expressions.
 */
namespace parser {

    char const* unknown_keyword_exception = "encountered unknown keyword while parsing statement";

    extern std::pair<ast::statement*, uint64_t> parse_let_statement(std::vector<token::token> tokens, uint64_t index);
    extern std::pair<ast::statement*, uint64_t> parse_if_statement(std::vector<token::token> tokens, uint64_t index);
    extern std::pair<ast::statement*, uint64_t> parse_while_statement(std::vector<token::token> tokens, uint64_t index);


    /**
     * @brief Parse keyword into statement.
     * 
     * @param tokens List of tokens.
     * @param index Index to start from.
     * @return std::pair<ast::statement*, uint64_t> 
     */
    std::pair<ast::statement*, uint64_t> switch_keywords(std::vector<token::token> tokens, uint64_t index) {

        std::pair<ast::statement*, uint64_t> output;

        if (tokens[index].name == token::keyword_let) {
            output = parse_let_statement(tokens, index);

        } else if(tokens[index].name == token::keyword_if) {
            output = parse_if_statement(tokens, index);

        } else if(tokens[index].name == token::keyword_while) {
            output = parse_while_statement(tokens, index);

        } else {
            throw error::at(unknown_keyword_exception, tokens[index]);
        }

        return output;
    }

    /**
     * @brief Parses statements into a block.
     * Function defined in statements.hpp.
     * 
     * @param tokens List of tokens.
     * @param index Index to start from.
     * @return std::pair<ast::block*, uint64_t> 
     */
    std::pair<ast::block*, uint64_t> parse_statements(std::vector<token::token> tokens, uint64_t index) {

        ast::block* parsed = new ast::block();

        auto parse_simple = [&](uint64_t index) {
            auto result = parse_expression(tokens, index);

            return std::pair<ast::statement*, uint64_t>
            (new ast::simple(result.first), result.second);
        };

        try {        
            for (; index < tokens.size(); index++) {
                auto current = tokens[index];

                if (current.name == token::punctuator_curly_close) {
                    return std::pair(parsed, index);
                }

                switch (current.type) {
                    case token::category::keywords:
                    {
                        auto output = switch_keywords(tokens, index);
                        parsed->add(output.first);
                        index = output.second - 1;
                        break;
                    }   
                    case token::category::identifier:
                    {
                        auto output = parse_simple(index);
                        parsed->add(output.first);
                        index = output.second;
                        break;
                    }
                    default:
                        continue;
                }
            }
        } catch (...) {
            delete parsed;
        }

        return std::pair(parsed, index);
    }
}