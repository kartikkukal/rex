/**
 * @file input.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Input function.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <iostream>

#include "../ast/node.hpp"
#include "../error.hpp"
#include "function.hpp"

namespace functions {

    /**
     * @brief Prints a prompt and inputs a string.
     */
    class input : public ast::node {
    public:

        input(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {

            auto input_prompt = [&](std::string prompt) {
                std::string input;
                std::cout << prompt;
                
                std::getline(std::cin, input);

                return input;
            };

            if (children.size() > 1) {
                throw error::position(arguements_exception, position, line);
            }
            if (children.size() == 0) {
                return input_prompt("");
            }

            std::any value = children[0]->evaluate(current);
            if (value.type() != typeid(std::string)) {
                throw error::position(type_exception, position, line);
            }

            std::string prompt = std::any_cast<std::string>(value);

            return input_prompt(prompt);
        }

        ~input() override = default;
    };
}