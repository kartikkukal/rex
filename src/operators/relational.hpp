/**
 * @file relational.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Relational operators.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include "../ast/node.hpp"
#include "../error.hpp"
#include "operators.hpp"

namespace operators {

    /**
     * @brief Node which performs relational comparisons.
     */
    class relational : public ast::node {
    public:
        enum class operators {
            greater_or_equal,
            smaller_or_equal,
            greater_than,
            smaller_than,
            not_equal,
            equal_to,
        };
        operators operation;

        relational(token::token token, operators operation)
            : ast::node(token)
            , operation(operation)
        {};

        bool is_terminal() override {
            return false;
        }

        /**
         * @brief Casts value to double and compares the values.
         * 
         * @param left_value std::any
         * @param right_value std::any
         * @return std::any 
         */
        std::any cast_double(std::any left_value, std::any right_value) {
            std::any result;

            double left_double = std::any_cast<double>(left_value);
            double right_double = std::any_cast<double>(right_value);

            switch (operation) {
                case operators::equal_to:
                    result = (left_double == right_double);
                    break;
                case operators::not_equal:
                    result = (left_double != right_double);
                    break;
                case operators::greater_or_equal:
                    result = (left_double >= right_double);
                    break;
                case operators::greater_than:
                    result = (left_double > right_double);
                    break;
                case operators::smaller_or_equal:
                    result = (left_double <= right_double);
                    break;
                case operators::smaller_than:
                    result = (left_double < right_double);
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        /**
         * @brief Casts value to int64 and compares the values.
         * 
         * @param left_value Result of left node
         * @param right_value Result of right node
         * @return std::any 
         */
        std::any cast_int64(std::any left_value, std::any right_value) {
            std::any result;

            int64_t left_number = std::any_cast<int64_t>(left_value);
            int64_t right_number = std::any_cast<int64_t>(right_value);

             switch (operation) {
                case operators::equal_to:
                    result = (left_number == right_number);
                    break;
                case operators::not_equal:
                    result = (left_number != right_number);
                    break;
                case operators::greater_or_equal:
                    result = (left_number >= right_number);
                    break;
                case operators::greater_than:
                    result = (left_number > right_number);
                    break;
                case operators::smaller_or_equal:
                    result = (left_number <= right_number);
                    break;
                case operators::smaller_than:
                    result = (left_number < right_number);
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        /**
         * @brief Casts value to string and compares them.
         * 
         * @param left_value std::any
         * @param right_value std::any
         * @return std::any 
         */
        std::any cast_string(std::any left_value, std::any right_value) {
            std::any result;

            std::string left_string = std::any_cast<std::string>(left_value);
            std::string right_string = std::any_cast<std::string>(right_value);

            switch (operation) {
                case operators::equal_to:
                    result = (left_string == right_string);
                    break;
                case operators::not_equal:
                    result = (left_string != right_string);
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        /**
         * @brief Casts value to bool and compares them.
         * 
         * @param left_value std::any
         * @param right_value std::any
         * @return std::any 
         */
        std::any cast_bool(std::any left_value, std::any right_value) {
            std::any result;

            bool left_bool = std::any_cast<bool>(left_value);
            bool right_bool = std::any_cast<bool>(right_value);

            switch (operation) {
                case operators::equal_to:
                    result = (left_bool == right_bool);
                    break;
                case operators::not_equal:
                    result = (left_bool != right_bool);
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        /**
         * @brief Evaluates the relational operator to bool.
         * 
         * @param current 
         * @return std::any 
         */
        std::any evaluate(ast::scope* current) override {
            if (children.size() != 2) {
                return NULL;
            }

            std::any left_value = children[0]->evaluate(current);
            std::any right_value = children[1]->evaluate(current);
            
            std::any result;

            if (left_value.type() == typeid(double) && right_value.type() == typeid(double)) {
                result = cast_double(left_value, right_value);

            } else if (left_value.type() == typeid(int64_t) && right_value.type() == typeid(int64_t)) {
                result = cast_int64(left_value, right_value);

            } else if (left_value.type() == typeid(std::string) && right_value.type() == typeid(std::string)) {
                result = cast_string(left_value, right_value);

            } else if (left_value.type() == typeid(bool) && right_value.type() == typeid(bool)) {
                result = cast_bool(left_value, right_value);

            } else {
                throw error::position(operator_type_exception, position, line);
            }

            return result;
        }

        ~relational() override = default;
    };
}