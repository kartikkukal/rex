/**
 * @file unary.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Unary operators.
 * @version 1.0
 * @date 2023-10-20
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include "../ast/node.hpp"
#include "../error.hpp"
#include "operators.hpp"

namespace operators {
    /**
     * @brief Unary operator node.
     */
    class unary : public ast::node {
    public:
        enum class operators {
            unary_not,
        };
        operators operation;

        unary(token::token token, operators operation)
            : ast::node(token)
            , operation(operation)
        {};

        bool is_terminal() override {
            return false;
        }

        std::any cast_bool(std::any value) {
            std::any result;

            bool value_bool = std::any_cast<bool>(value);

            switch (operation) {
                case operators::unary_not:
                    result = !value_bool;
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 1) {
                return NULL;
            }

            std::any value = children[0]->evaluate(current);
            std::any result;

            if (value.type() == typeid(bool)) {
                result = cast_bool(value);

            } else {
                throw error::position(operator_type_exception, position, line);
            }

            return result;
        }

        ~unary() override = default;
    };
}