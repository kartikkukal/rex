/**
 * @file index.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Indexing functions for iterables.
 * @version 1.0
 * @date 2023-10-19
 * 
 * @copyright Copyright (c) 2023
 */


#pragma once

#include "../ast/node.hpp"
#include "../error.hpp"
#include "function.hpp"

namespace functions {
    const char* iterable_index_out_of_bounds_exception = "iterable index out of bounds";

    /**
     * @brief Takes an iterable and an index as an arguement
     * and returns the iterable element at that index.
     */
    class get : public ast::node {
    public:

        get(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 2) {
                throw error::position(arguements_exception, position, line);
            }

            std::any iterable = children[0]->evaluate(current);
            std::any index = children[1]->evaluate(current);

            if (index.type() != typeid(int64_t)) {
                throw error::position(type_exception, position, line);
            }

            int64_t vector_index = std::any_cast<int64_t>(index);

            if (vector_index < 0) {
                throw error::position(iterable_index_out_of_bounds_exception, position, line);
            }

            uint64_t cast_index = static_cast<uint64_t>(vector_index);

            if (iterable.type() == typeid(std::vector<std::any>)) {
                auto vector = std::any_cast<std::vector<std::any>>(iterable);

                if (cast_index >= vector.size()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                return vector.at(cast_index);

            } else if (iterable.type() == typeid(std::string)) {
                auto string = std::any_cast<std::string>(iterable);

                if (cast_index >= string.length()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                return std::string(1, string.at(cast_index));
            }

            throw error::position(type_exception, position, line);
        }

        ~get() override = default;
    };

    /**
     * @brief Takes an iterable, an element and an index
     * as an arguement and sets the element at that index
     * and returns the iterable.
     */
    class set : public ast::node {
    public:

        set(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        }

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 3) {
                throw error::position(arguements_exception, position, line);
            }

            std::any iterable = children[0]->evaluate(current);
            std::any element = children[1]->evaluate(current);
            std::any index = children[2]->evaluate(current);

            if (index.type() != typeid(int64_t)) {
                throw error::position(type_exception, position, line);
            }

            int64_t vector_index = std::any_cast<int64_t>(index);

            if (vector_index < 0) {
                throw error::position(iterable_index_out_of_bounds_exception, position, line);
            }

            uint64_t cast_index = static_cast<uint64_t>(vector_index);

            if (iterable.type() == typeid(std::vector<std::any>)) {
                auto vector = std::any_cast<std::vector<std::any>>(iterable);

                if (cast_index >= vector.size()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                vector[cast_index] = element;

                return vector;

            } else if (iterable.type() == typeid(std::string)) {
                auto string = std::any_cast<std::string>(iterable);

                if (element.type() != typeid(std::string)) {
                    throw error::position(type_exception, position, line);
                }

                if (cast_index >= string.length()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                auto character = std::any_cast<std::string>(element);

                if (character.length() != 1) {
                    throw error::position(type_exception, position, line);
                }

                return string.replace(cast_index, 1, character);
            }

            throw error::position(type_exception, position, line);
        }

        ~set() override = default;
    };

    /**
     * @brief Takes an iterable and an element as arguement
     * and inserts the element in the iterable and returns 
     * the updated iterable.
     */
    class append : public ast::node {
    public:

        append(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 2) {
                throw error::position(arguements_exception, position, line);
            }
            std::any iterable = children[0]->evaluate(current);
            std::any value = children[1]->evaluate(current);

            if (iterable.type() == typeid(std::vector<std::any>)) {
                auto vector = std::any_cast<std::vector<std::any>>(iterable);
                vector.push_back(value);

                return vector;

            } else if (iterable.type() == typeid(std::string)) {
                
                if (value.type() != typeid(std::string)) {
                    throw error::position(type_exception, position, line);
                }

                auto string = std::any_cast<std::string>(iterable);
                auto element = std::any_cast<std::string>(value);

                string.append(element);
                return string;
            }
            
            throw error::position(type_exception, position, line);
        }

        ~append() override = default;
    };

    /**
     * @brief Takes an iterable, an element and an index as
     * arguement and inserts the element at the given index,
     * then returns the updated iterable.
     */
    class insert : public ast::node {
    public:

        insert(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 3) {
                throw error::position(arguements_exception, position, line);
            }
            std::any iterable = children[0]->evaluate(current);
            std::any value = children[1]->evaluate(current);
            std::any index = children[2]->evaluate(current);

            if (index.type() != typeid(int64_t)) {
                throw error::position(type_exception, position, line);
            }

            int64_t vector_index = std::any_cast<int64_t>(index);

            if (vector_index < 0) {
                throw error::position(iterable_index_out_of_bounds_exception, position, line);
            }

            uint64_t cast_index = static_cast<uint64_t>(vector_index);

            if (iterable.type() == typeid(std::vector<std::any>)) {
                auto vector = std::any_cast<std::vector<std::any>>(iterable);

                if (cast_index >= vector.size()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                vector.insert(vector.begin() + cast_index, value);
                return vector;
                
            } else if (iterable.type() == typeid(std::string)) {

                if (value.type() != typeid(std::string)) {
                    throw error::position(type_exception, position, line);
                }

                auto string = std::any_cast<std::string>(iterable);
                auto element = std::any_cast<std::string>(value);

                if (cast_index >= string.length()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                string.insert(cast_index, element);
                return string;
            }

            throw error::position(type_exception, position, line);
        }

        ~insert() override = default;
    };

    /**
     * @brief Takes an iterable and an index as arguement
     * and removes the element at the given index and
     * returns the updated iterable.
     */
    class remove : public ast::node {
    public:

        remove(token::token token)
            : ast::node(token)
        {};

        bool is_terminal() override {
            return false;
        };

        std::any evaluate(ast::scope* current) override {
            if (children.size() != 2) {
                throw error::position(arguements_exception, position, line);
            }
            std::any iterable = children[0]->evaluate(current);
            std::any index = children[1]->evaluate(current);

            if (index.type() != typeid(int64_t)) {
                throw error::position(type_exception, position, line);
            }
            int64_t vector_index = std::any_cast<int64_t>(index);

            if (vector_index < 0) {
                throw error::position(iterable_index_out_of_bounds_exception, position, line);
            }

            uint64_t cast_index = static_cast<uint64_t>(vector_index);

            if (iterable.type() == typeid(std::vector<std::any>)) {

                auto vector = std::any_cast<std::vector<std::any>>(iterable);

                if (cast_index >= vector.size()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                vector.erase(vector.begin() + cast_index);
                return vector;
                
            } else if (iterable.type() == typeid(std::string)) {
                
                auto string = std::any_cast<std::string>(iterable);

                if (cast_index >= string.length()) {
                    throw error::position(iterable_index_out_of_bounds_exception, position, line);
                }

                string.erase(cast_index, 1);
                return string;
            }

            throw error::position(type_exception, position, line);
        }

        ~remove() override = default;
    };
}