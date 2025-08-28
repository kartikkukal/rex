/**
 * @file length.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Length function.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include "../ast/node.hpp"
#include "../error.hpp"
#include "function.hpp"

namespace functions {
    /**
     * @brief Returns the length of an array or
     * the number of characters of a string.
     */
    class length : public ast::node {
    public:

        length(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 1) {
                throw arguements_exception;
            }
            std::any value = children[0]->evaluate(current);

            int64_t length = 0;

            if (value.type() == typeid(std::vector<std::any>)) {
                auto vector = std::any_cast<std::vector<std::any>>(value);
                length = static_cast<int64_t>(vector.size());

            } else if (value.type() == typeid(std::string)) {
                auto string = std::any_cast<std::string>(value);
                length = static_cast<int64_t>(string.length());

            } else {
                throw error::position(type_exception, position, line);
            }

            return length;
        }

        ~length() override = default;
    };
}
