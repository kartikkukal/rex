/**
 * @file node.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief General node class.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <any>

#include "../token.hpp"
#include "scope.hpp"

namespace ast {

    /**
     * @brief Base class for expressions and operators.
     * Node class forms a node in a binary tree.
     */
    class node {
    private:
        std::any value = NULL;

    public:
        /**
         * @brief Position of the token of the node.
         */
        int position = 0;

        /**
         * @brief Line number of the token of the node.
         */
        int line = 0;

        /**
         * @brief String representation of the token.
         */
        std::string name = "";

        /**
         * @brief  Category of the token.
         */
        token::category category = token::category::none;
        
        node* parent = NULL;
        std::vector<node*> children;

        node()
            : position(-1)
            , line(-1)
            , name("")
            , category(token::category::none)
        {};

        node (token::token token)
            : position(token.position)
            , line(token.line)
            , name(token.name)
            , category(token.type)
        {};

        node (token::token token, std::any value)
            : value(value)
            , position(token.position)
            , line(token.line)
            , name(token.name)
            , category(token.type)
        {};

        /**
         * @brief Insert child into node.
         * 
         * @param child unique_ptr to child to be inserted
         * @return true If node is able to insert child
         * @return false If node is not able to insert child
         */
        bool insert(node* child) {
            children.push_back(child);
            child->parent = this;

            return true;
        }

        /**
         * @brief Set the parent node.
         * 
         * @param set Parent node to be set
         * @return true If parent node is set
         * @return false If parent node is not set
         */
        bool set_parent(node* set) {
            if (set->insert(this)) {
                parent = set;
                return true;
            }
            return false;
        }

        /**
         * @brief Removes children pointers from node.
         */
        void clear() {
            children.clear();
        }

        /**
         * @brief Indicates whether a node is of terminal type, i.e. a final node.
         * 
         * @return true 
         * @return false 
         */
        virtual bool is_terminal() {
            return true;
        }

        /**
         * @brief Set the value of node.
         * 
         * @param set std::any
         */
        virtual void set_value([[maybe_unused]] scope* current, [[maybe_unused]] std::any set) {
            return;
        };

        /**
         * @brief Evaluate the node to a value.
         * 
         * @return std::any 
         */
        virtual std::any evaluate([[maybe_unused]] scope* current) {
            return value;
        }

        virtual ~node() {
            for (auto child : children) {
                delete child;
            }
        };
    };

    /**
     * @brief This node returns the result of its 
     * first child only.
     */
    class single : public node {
    public:
        single()
            : node()
        {};

        bool is_terminal() override {
            return true;
        };

        std::any evaluate(scope* current) override {
            if (children.size() == 1) {
                return children[0]->evaluate(current);
            }
            return NULL;
        }

        ~single() override = default;
    };
}