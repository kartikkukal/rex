/**
 * @file print.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Print function.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <inttypes.h>
#include <iostream>
#include <sstream>

#include "../ast/node.hpp"
#include "../error.hpp"
#include "function.hpp"

namespace functions {

    /**
     * @brief Prints all the arguements of the function.
     * 
     * Casts all arguements to their types and passes it
     * to std::cout. Also adds a newline when line is true.
     */
    class print : public ast::node {
    public:
        bool line;

        print(token::token token, bool line)
            : ast::node(token)
            , line(line)
        {};

        bool is_terminal() override {
            return false;
        };

        void cast_value (std::ostream& output, std::any value) {
            if (value.type() == typeid(double)) {
                output << std::any_cast<double>(value);

            } else if (value.type() == typeid(int64_t)) {
                output << std::any_cast<int64_t>(value);

            } else if (value.type() == typeid(bool)) {
                output << std::any_cast<bool>(value);

            } else if (value.type() == typeid(std::string)) {
                output << std::any_cast<std::string>(value);

            } else if (value.type() == typeid(std::vector<std::any>)) {
                auto vector = std::any_cast<std::vector<std::any>>(value);
                output << join_values(", ", "[", "]", vector);

            } else {
                throw error::position(type_exception, position, line);
            }
        }

        std::string join_values (
            std::string seperator, std::string begin,
            std::string end, std::vector<std::any> values) {

            std::ostringstream output;
            output << begin;

            bool first = true;
            for (auto value : values) {
                if (!first) output << seperator;

                cast_value(output, value);
                first = false;
            }

            output << end;

            return output.str();
        }

        /**
         * @brief Print children.
         * 
         * @param current
         * @return std::any 
         */
        std::any evaluate(ast::scope* current) override {

            for (auto child : children) {
                cast_value(std::cout, child->evaluate(current));
            }

            if (line) std::cout << std::endl;
            
            return NULL;
        }

        ~print() override = default;
    };
}