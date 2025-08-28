/**
 * @file statements.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief General statement class.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <stdint.h>
#include <memory>
#include <map>
#include <any>

#include "../error.hpp"
#include "scope.hpp"
#include "node.hpp"


/**
 * @brief Holds the abstract syntax tree components.
 */
namespace ast {

    /**
     * @brief Generic statement class, contains the run method.
     */
    class statement {
    public:
        virtual void run(scope* current) = 0;
        virtual ~statement() = default;
    };

    /**
     * @brief Generic block which holds statements and runs
     * them inside a scope, then pops the scope.
     */
    class block {
    public:
        std::vector<statement*> statements;

        void add(statement* statement) {
            statements.push_back(statement);
        }

        void run(scope* current) {
            current->add_scope();
            for (auto statement : statements) {
                statement->run(current);
            }
            current->pop_scope();
        }

        ~block() {
            for(auto statement : statements) {
                delete statement;
            }
        }
    };

    /**
     * @brief Simple statement with only an expression.
     */
    class simple : public statement {
    public:
        node* expression;

        simple(node* expression)
            : expression(expression)
        {};

        void run(scope* current) {
            expression->evaluate(current);
        }

        ~simple() override {
            delete expression;
        }
    };

    /**
     * @brief Declaration "let" statement which declares
     * and sets a variable.
     */
    class declare : public statement {
    public:
        std::string identifier;
        node* expression;

        declare(std::string identifier, node* expression)
            : identifier(identifier)
            , expression(expression)
        {};

        void run(scope* current) override {
            current->declare_identifier(identifier);
            expression->evaluate(current);
        }

        ~declare() override {
            delete expression;
        }
    };

    const char* expected_condition_exception = "expected condition after if statement";

    /**
     * @brief If, else if and else statement.
     */
    class conditional : public statement {
    public:
        std::vector<node*> expressions;
        std::vector<block*> blocks;

        void run(scope* current) override {
            uint64_t index = 0;
            bool executed = false;
            for (;index < expressions.size(); index++) {

                std::any value = expressions[index]->evaluate(current);

                if (value.type() != typeid(bool)) {
                    throw error::position(expected_condition_exception,
                     expressions[index]->position, expressions[index]->line);
                }

                bool condition = std::any_cast<bool>(value);
                if (condition) {
                    blocks[index]->run(current);
                    executed = true;
                    break;
                }
            }

            if (blocks.size() > expressions.size() && !executed) {
                blocks[index]->run(current);
            }
        }

        ~conditional() override {
            for (auto expression : expressions) {
                delete expression;
            }
            for (auto block : blocks) {
                delete block;
            }
        }
    };

    /**
     * @brief While loop statement.
     */
    class loop : public statement {
    public:
        node* expression;
        block* statements;

        loop(node* expression, block* statements)
            : expression(expression)
            , statements(statements)
        {};

        void run(scope* current) override {
            auto evaluate = [&]() {
                std::any value = expression->evaluate(current);
                if (value.type() != typeid(bool)) {
                    throw error::position(expected_condition_exception,
                     expression->position, expression->line);
                }
                return std::any_cast<bool>(value);
            };

            while (evaluate()) {
                statements->run(current);
            }
        }

        ~loop() override {
            delete expression;
            delete statements;
        }
    };
}