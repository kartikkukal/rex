/**
 * @file array.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Array functions.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <inttypes.h>

#include "../ast/node.hpp"
#include "../error.hpp"
#include "function.hpp"

namespace functions {

    /**
     * @brief Makes an array from the arguements and returns it.
     */
    class array : public ast::node {
    public:

        array(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            std::vector<std::any> values;

            for (auto node : children) {
                std::any value = node->evaluate(current);
                values.push_back(value);
            }

            return values;
        }

        ~array() override = default;
    };
}