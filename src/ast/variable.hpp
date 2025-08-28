/**
 * @file variable.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Variable with identifier.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include "../error.hpp"
#include "node.hpp"

namespace ast {
    /**
     * @brief Node which holds a scope identifier
     */
    class variable : public node {
    public:

        variable(token::token token)
            : node(token)
        {};

        bool is_terminal() override {
            return true;
        }

        void set_value(scope* current, std::any set) override {
            try {
                current->set_identifier(name, set);
            } catch (char const* exception) {
                throw error::position(exception, position, line);
            }
        }

        std::any evaluate(scope* current) override {
            try {
                return current->get_identifier(name);
            } catch (char const* exception) {
                throw error::position(exception, position, line);
            }
        }

        ~variable() override = default;
    };
}