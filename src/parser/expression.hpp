/**
 * @file expression.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Parses expressions.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <stdint.h>
#include <string>

#include "../functions/length.hpp"
#include "../functions/types.hpp"
#include "../functions/print.hpp"
#include "../functions/input.hpp"
#include "../functions/array.hpp"
#include "../functions/index.hpp"

#include "../ast/variable.hpp"
#include "../ast/node.hpp"
#include "../error.hpp"
#include "operator.hpp"

namespace parser {

    char const* unknown_function_exception = "unknown function";
    
    /**
     * @brief Parses identifier into function pointer.
     * 
     * @param token Identifier to parse.
     * @return ast::node* 
     */
    ast::node* parse_function(token::token token) {
        ast::node* new_node;

        if (token.name ==  "println") {
            new_node = new functions::print(token, true);

        } else if (token.name == "print") {
            new_node = new functions::print(token, false);

        } else if (token.name == "input") {
            new_node = new functions::input(token);

        } else if (token.name == "integer") {
            new_node = new functions::integer(token);

        } else if (token.name == "string") {
            new_node = new functions::string(token);

        } else if (token.name == "decimal") {
            new_node = new functions::decimal(token);

        } else if (token.name == "array") {
            new_node = new functions::array(token);

        } else if (token.name == "get") {
            new_node = new functions::get(token);

        } else if (token.name == "set") {
            new_node = new functions::set(token);

        } else if (token.name == "append") {
            new_node = new functions::append(token);

        } else if (token.name == "length") {
            new_node = new functions::length(token);

        } else if (token.name == "insert") {
            new_node = new functions::insert(token);

        } else if (token.name == "remove") {
            new_node = new functions::remove(token);

        } else {
            throw error::at(invalid_operator_exception, token);
        }

        return new_node;
    }

    std::pair<ast::node*, uint64_t> parse_expression
        (std::vector<token::token> tokens, uint64_t index = 0);

    /**
     * @brief Splits arguements inside brackets and parses them.
     * 
     * @param tokens Tokens vector to parse.
     * @param index Starting index to parse from.
     * 
     * @return std::pair<std::vector<ast::node*>, uint64_t> 
     */
    std::pair<std::vector<ast::node*>, uint64_t> split_and_parse
        (std::vector<token::token> tokens, uint64_t index) {
        
        std::vector<std::vector<token::token>> parsed;
        std::vector<token::token> buffer;

        // Move to token inside brackets.
        index += 1;
        int32_t brackets = 1;

        for (; index < tokens.size(); index++) {
            auto current = tokens[index];

            if (current.name == token::punctuator_round_open) {
                brackets++;
            }
            if (current.name == token::punctuator_round_close) {
                brackets--;
            }

            if (brackets == 0) {
                break;
            }

            if (current.name == token::punctuator_comma && brackets == 1) {
                parsed.push_back(buffer);
                buffer.clear();
                continue;
            }

            buffer.push_back(current);
        }
        if (buffer.size() > 0) {
            parsed.push_back(buffer);
        }

        std::vector<ast::node*> nodes;
        try {
            for (auto tokens : parsed) {
                auto output = parse_expression(tokens);
                nodes.push_back(output.first);
            }
        } catch(...) {
            for (auto node : nodes) {
                delete node;
            }
        }

        return std::pair(nodes, index);
    }

    char const* unknown_token_exception = "encountered unknown token while parsing expression";
    char const* invalid_equality_exception = "invalid use of equality operator";
    char const* invalid_literal_exception = "encountered invalid literal";

    /**
     * @brief Parses an expression and returns the root node.
     * 
     * @param tokens List of tokens.
     * @param index Starting index (default 0).
     * @return std::pair<ast::node*, uint64_t> 
     */
    std::pair<ast::node*, uint64_t> parse_expression
        (std::vector<token::token> tokens, uint64_t index) {

        ast::node* root = new ast::single();

        try {
            for (;index < tokens.size(); index++) {
                auto current = tokens[index];

                // Try to peek next token or return blank token.
                auto peek = [&](uint64_t index) {
                    if ((index + 1) < tokens.size()) {
                        return tokens[index + 1];
                    }
                    return token::token("", token::category::none, -1, -1);
                };

                if (current.type == token::category::none ||
                    current.type == token::category::keywords ||
                    current.name == token::punctuator_curly_open ||
                    current.name == token::punctuator_curly_close ||
                    current.name == token::punctuator_round_close ||
                    current.name == token::punctuator_semicolon) {
                    
                    // Return parse tree when encountering special token.
                    return std::pair(root, index);

                } else if (current.type == token::category::numeric) {

                    ast::node* new_node;

                    if (current.name.find('.') != std::string::npos) {
                        new_node = new ast::node(current, std::stod(current.name));
                    } else {
                        new_node = new ast::node(current, static_cast<int64_t>(std::stoll(current.name)));
                    }
                    
                    if(!root->insert(new_node))  {
                        delete new_node;
                        throw error::at(invalid_literal_exception, current);
                    }

                } else if (current.type == token::category::string) {

                    // Parse string token
                    auto new_node = new ast::node(current, current.name);

                    if(!root->insert(new_node))  {
                        delete new_node;
                        throw error::at(invalid_literal_exception, current);
                    }

                } else if (current.type == token::category::identifier) {

                    ast::node* new_node;

                    auto insert_constant = [&](std::any value) {
                        new_node = new ast::node(current, value);

                        if(!root->insert(new_node))  {
                            delete new_node;
                            throw error::at(invalid_literal_exception, current);
                        }
                    };

                    // Check reserved identifiers

                    if (current.name == "true") {
                        insert_constant(true);
                        continue;

                    } else if (current.name == "false") {
                        insert_constant(false);
                        continue;
                        
                    }

                    // Parse identifier as either variable or function

                    if (peek(index).name == token::punctuator_round_open) {
                        new_node = parse_function(current);
                    } else {
                        new_node = new ast::variable(current);
                    }

                    if(!root->insert(new_node))  {
                        delete new_node;
                        throw error::at(invalid_literal_exception, current);
                    }

                    if(peek(index).name == token::punctuator_round_open) {
                        root = new_node;
                    }

                } else if (current.type == token::category::operators) {

                    auto free_node = [&](ast::node* new_node) {
                        if (root->name == "") {
                            root->clear();
                            delete root;
                        }
                        root = new_node;
                    };

                    auto new_node = parse_operator(current);

                    // Parse all nodes after equal operator and attach them.
                    if (current.name == token::operator_equal) {
                        auto output = parse_expression(tokens, index + 1);
                        index = output.second - 1;
                        
                        if (root->children.size() != 1) {
                            delete new_node;
                            throw error::at(invalid_equality_exception, current);
                        }
                        root->children[0]->set_parent(new_node);
                        
                        if (!new_node->insert(output.first)) {
                            delete new_node;
                            throw error::at(invalid_equality_exception, current);
                        }
                        
                        free_node(new_node);
                        continue;
                    }

                    // Make the new operator as parent.
                    if (!root->is_terminal()) {
                        root->set_parent(new_node);

                    } else {
                        for (auto child : root->children) {
                            child->set_parent(new_node);
                        }
                    }

                    free_node(new_node);
                    
                } else if (current.name == token::punctuator_round_open) {

                    // Parses the token inside brackets and attaches to root.
                    auto output = split_and_parse(tokens, index);

                    root->children.insert(root->children.end(),
                    output.first.begin(), output.first.end());

                    index = output.second;
                    
                    // Move to parent node if current node is identifier.
                    if (root->category == token::category::identifier) {
                        root = root->parent;
                    }

                } else {
                    throw error::at(unknown_token_exception, current);
                }
            }
        } catch(const char* exception) {
            std::cerr << exception << std::endl;
            delete root;

        } catch (...) {
            std::cout << tokens.at(index).line << std::endl;
            delete root;
        }
        return std::pair(root, index);
    }
}