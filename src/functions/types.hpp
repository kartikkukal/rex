/**
 * @file types.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Type conversion functions.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <inttypes.h>
#include <string>

#include "../ast/node.hpp"
#include "../error.hpp"
#include "function.hpp"

namespace functions {

    
    const char* invalid_character_exception = "invalid character in integer type cast";

    /**
     * @brief Converts string or int64 arguement to double.
     * 
     * Takes one arguement of type string or int64 and returns
     * a double with the value represented in the string.
     */
    class decimal : public ast::node {
    public:
        decimal(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        bool check_number(std::string number) {
            const std::string digits = "0123456789";
            const char decimal = '.';

            bool is_number = true;
            bool contains_decimal = false;

            for (char digit : number) {
                bool is_digit = digits.find(digit) != std::string::npos;
                bool is_decimal = (digit == decimal) && !contains_decimal;

                if (is_decimal) contains_decimal = true;

                if (!is_digit && !is_decimal) {
                    is_number = false;
                    break;
                }
            }

            return is_number;
        }

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 1) {
                throw error::position(arguements_exception, position, line);
            }

            std::any value = children[0]->evaluate(current);
            double number = 0.0;

            if (value.type() == typeid(std::string)) {
                std::string string = std::any_cast<std::string>(value);
                if (!check_number(string)) {
                    throw error::position(invalid_character_exception, position, line);
                }
                number = std::stod(string);

            } else if (value.type() == typeid(int64_t)) {
                int64_t integer = std::any_cast<int64_t>(value);
                number = static_cast<double>(integer);

            } else {
                throw error::position(type_exception, position, line);
            }

            return number;
        }

        ~decimal() override = default;
    };

    /**
     * @brief Converts string or double arguement to int64.
     * 
     * Takes one arguement of type string or double and returns 
     * an int64 with the value represented in the string.
     */
    class integer : public ast::node {
    public:
        integer(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        bool check_number(std::string number) {
            const std::string digits = "0123456789";

            bool is_number = true;

            for (char digit : number) {
                if (digits.find(digit) == std::string::npos) {
                    is_number = false; 
                    break;
                }
            }

            return is_number;
        }

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 1) {
                throw error::position(arguements_exception, position, line);
            }

            std::any value = children[0]->evaluate(current);
            int64_t integer = 0;

            if (value.type() == typeid(std::string)) {
                std::string string = std::any_cast<std::string>(value);
                if (!check_number(string)) {
                    throw error::position(invalid_character_exception, position, line);
                }
                integer = static_cast<int64_t>(std::stoll(string));

            } else if (value.type() == typeid(double)) {
                double number = std::any_cast<int64_t>(value);
                integer = static_cast<int64_t>(number);

            } else {
                throw error::position(type_exception, position, line);
            }

            return integer;
        }

        ~integer() override = default;
    };

    /**
     * @brief Converts double or int64 arguement to string.
     * 
     * Takes one arguement of type double and converts
     * it into a string.
     */
    class string : public ast::node {
    public:
        string(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 1) {
                throw error::position(arguements_exception, position, line);
            }

            std::any value = children[0]->evaluate(current);
            std::string string;

            if (value.type() == typeid(double)) {
                double number = std::any_cast<double>(value);
                string = std::to_string(number);

            } else if (value.type() == typeid(int64_t)) {
                int64_t number = std::any_cast<int64_t>(value);
                string = std::to_string(number);

            } else {
                throw error::position(type_exception, position, line);
            }

            return string;
        }

        ~string() override = default;
    };
}