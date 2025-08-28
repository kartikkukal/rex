/**
 * @file scope.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Variable scopes.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <stdint.h>
#include <iostream>
#include <vector>
#include <map>
#include <any>

namespace ast {

    char const* variable_declared_exception = "variable already declared in current scope";
    char const* identifier_blank_exception = "identifier is blank";
    char const* identifier_does_not_exist = "identifier does not exist in any scope";

    /**
     * @brief Holds identifiers and values in layered sets.
     */
    class scope {
    public:
        std::vector<std::map<std::string, std::any>> scopes;

        scope() {
            scopes.push_back(std::map<std::string, std::any>());
        }

        /**
         * @brief Add a scope onto the scope vector.
         */
        void add_scope() {
            scopes.push_back(std::map<std::string, std::any>());
        }

        /**
         * @brief Pops the last scope.
         */
        void pop_scope() {
            // Debugging:

            scopes.pop_back();
        }

        /**
         * @brief Declares an identifier in the current scope.
         * 
         * @param identifier Identifier to declare.
         */
        void declare_identifier(std::string identifier) {
            if (scopes.back().contains(identifier)) {
                throw variable_declared_exception;
            }
            if (identifier == "") {
                throw identifier_blank_exception;
            }
            
            scopes.back()[identifier] = NULL;
        }

        /**
         * @brief Get the identifier from current or previous scope.
         * 
         * @param identifier Identifier to get.
         * @return std::any 
         */
        std::any get_identifier(std::string identifier) {
            // Traverse from the outer scope to the inner scope.
            for (int64_t index = (scopes.size() - 1); index >= 0; index--) {
                if (scopes.at(index).contains(identifier)) {
                    return scopes.at(index).at(identifier);
                }
            }

            throw identifier_does_not_exist;
        }

        /**
         * @brief Set the identifier in current scope.
         * 
         * @param identifier Identifier to set.
         * @param value Value to set.
         */
        void set_identifier(std::string identifier, std::any value) {

            for (int64_t index = (scopes.size() - 1); index >= 0; index--) {
                if (scopes.at(index).contains(identifier)) {
                    scopes[index][identifier] = value;
                    return;
                }
            }

            throw identifier_does_not_exist;
        }

        /**
         * @brief Dumps all the variables at the current
         * scope level.
         */
        void debug_dump_scopes() {
            const std::string indent = "   ";
            std::string current = "";
            for (auto scope : scopes) {
                for (const auto [key, value] : scope) {
                    std::cout << current << key << ": ";

                    if (value.type() == typeid(double)) {
                        std::cout << std::any_cast<double>(value);
                    }
                    if (value.type() == typeid(bool)) {
                        std::cout << std::any_cast<bool>(value);
                    }
                    if (value.type() == typeid(int)) {
                        std::cout << std::any_cast<int>(value);
                    }
                    if (value.type() == typeid(std::string)) {
                        std::cout << std::any_cast<std::string>(value);
                    }
                    std::cout << std::endl;
                }

                current.append(indent);
            }
        }
    };
}