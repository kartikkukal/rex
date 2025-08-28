/**
 * @file statements.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Parses statements.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <vector>

#include "expression.hpp"
#include "../token.hpp"
#include "parser.hpp"

namespace parser {

    char const* let_expected_token_exception = "expected token after let statement";
    char const* let_expected_identifier_exception = "expected identifier after let statement";

    extern std::pair<ast::block*, uint64_t> parse_statements(std::vector<token::token> tokens, uint64_t index = 0);

    /**
     * @brief Parses a let statement.
     * 
     * @param tokens List of tokens.
     * @param index Index to start from.
     * @return std::pair<ast::statement*, uint64_t>
     */
    std::pair<ast::statement*, uint64_t> parse_let_statement(std::vector<token::token> tokens, uint64_t index) {
        token::token next;
        if ((index + 1) < tokens.size()) {
            next = tokens[index + 1];

        } else {
            throw error::at(let_expected_token_exception, tokens[index]);
        }
        
        if (next.type != token::category::identifier) {
            throw error::at(let_expected_identifier_exception, tokens[index]);
        }

        auto result = parse_expression(tokens, index + 1);
        index = result.second - 1;

        return std::pair(new ast::declare(next.name, result.first), index);
    }

    char const* block_expected_exception = "expeceted block statement";

    /**
     * @brief Parses an if statement.
     * 
     * @param tokens List of tokens.
     * @param index Index to start from.
     * @return std::pair<ast::statement*, uint64_t>
     */
    std::pair<ast::statement*, uint64_t> parse_if_statement(std::vector<token::token> tokens, uint64_t index) {

        auto is_last = [&](unsigned int index) {
            if(index == tokens.size() - 1) {
                return true;
            }
            return false;
        };

        ast::conditional* if_statement = new ast::conditional();
        
        try {
            while (
                tokens[index].name == token::keyword_if || 
                tokens[index].name == token::keyword_else_if ||
                tokens[index].name == token::keyword_else
            ) {
                // Parse expressions.
                if (tokens[index].name != token::keyword_else) {
                    auto expression = parse_expression(tokens, index + 1);
                    if_statement->expressions.push_back(expression.first);

                    index = expression.second;
                } else {
                    index += 1;
                }

                if (tokens[index].name != token::punctuator_curly_open) {
                    throw error::at(block_expected_exception, tokens[index]);
                }
                
                // Parse blocks.
                auto block = parse_statements(tokens, index + 1);
                if_statement->blocks.push_back(block.first);
                index = block.second;

                if(!is_last(index)) index++;
            }
        } catch (...) {
            delete if_statement;
        }

        return std::pair(if_statement, index);
    }

    /**
     * @brief Parses a while statement.
     * 
     * @param tokens List of tokens.
     * @param index Index to start from.
     * @return std::pair<ast::statement*, uint64_t>
     */
    std::pair<ast::statement*, uint64_t> parse_while_statement(std::vector<token::token> tokens, uint64_t index) {

        auto is_last = [&](unsigned int index) {
            if(index == tokens.size() - 1) {
                return true;
            }
            return false;
        };

        // Parse statement.
        auto expression = parse_expression(tokens, index + 1);
        index = expression.second;

        if (tokens[index].name != token::punctuator_curly_open) {
            throw error::at(block_expected_exception, tokens[index]);
        }

        // Parse block.
        auto block = parse_statements(tokens, index + 1);
        index = block.second;

        if(!is_last(index)) index++;

        return std::pair(new ast::loop(expression.first, block.first), index);
    }
}