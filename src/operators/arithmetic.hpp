/**
 * @file arithmetic.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Arithmetic operators.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <inttypes.h>
#include <math.h>

#include "../ast/node.hpp"
#include "../error.hpp"
#include "operators.hpp"

namespace operators {

    /**
     * @brief Node which performs arithmetic operations.
     */
    class arithmetic : public ast::node {
    public:
        enum class operators {
            add,
            subtract,
            multiply,
            divide,
            modulus,
        };
        operators operation;
        bool augmented;

        arithmetic(token::token token, operators operation, bool augmented)
            : ast::node(token)
            , operation(operation)
            , augmented(augmented)
        {};

        bool is_terminal() override {
            return false;
        }

        /**
         * @brief Casts to double and computes the operator.
         * 
         * @param left_value Result of left node
         * @param right_value Result of right node
         * @return std::any 
         */
        std::any cast_double(std::any left_value, std::any right_value) {
            std::any result;

            double left_double = std::any_cast<double>(left_value);
            double right_double = std::any_cast<double>(right_value);

            switch (operation) {
                case operators::add:
                    result = left_double + right_double;
                    break;
                case operators::subtract:
                    result = left_double - right_double;
                    break;
                case operators::multiply:
                    result = left_double * right_double;
                    break;
                case operators::divide:
                    result = left_double / right_double;
                    break;
                case operators::modulus:
                    result = std::fmod(left_double, right_double);
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        /**
         * @brief Casts to int64 and computes the operator.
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
                case operators::add:
                    result = left_number + right_number;
                    break;
                case operators::subtract:
                    result = left_number - right_number;
                    break;
                case operators::multiply:
                    result = left_number * right_number;
                    break;
                case operators::divide:
                    result = left_number / right_number;
                    break;
                case operators::modulus:
                    result = left_number % right_number;
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }
        
        /**
         * @brief Casts to std::string and computes the operator.
         * 
         * @param left_value Result of left node
         * @param right_value Result of right node 
         * @return std::any 
         */
        std::any cast_string(std::any left_value, std::any right_value) {
            std::any result;

            std::string left_string = std::any_cast<std::string>(left_value);
            std::string right_string = std::any_cast<std::string>(right_value);
            
            switch (operation) {
                case operators::add:
                    result = left_string + right_string;
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        /**
         * @brief Evaluates the arithmetic operator according to type.
         * 
         * @param current Current scope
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

            } else {
                throw error::position(operator_type_exception, position, line);
            }

            if (augmented) {
                children[0]->set_value(current, result);
            }

            return result;
        };

        ~arithmetic() override = default;
    };

    /**
     * @brief Sets first child's value to the second child's value.
     */
    class equal : public ast::node {
    public:

        equal(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 2) {
                return NULL;
            }

            children[0]->set_value(current, children[1]->evaluate(current));
            
            return NULL;
        }

        ~equal() override = default;
    };
}