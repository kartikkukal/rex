/**
 * @file binary.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Binary operators.
 * @version 1.0
 * @date 2023-10-19
 * 
 * @copyright Copyright (c) 2023
 */

#include "../ast/node.hpp"
#include "../error.hpp"
#include "operators.hpp"

namespace operators {
    /**
     * @brief Node which performs binary comparisons.
     */
    class binary : public ast::node {
    public:
        enum class operators {
            binary_and,
            binary_or
        };
        operators operation;

        binary(token::token token, operators operation)
            : ast::node(token)
            , operation(operation)
        {};

        bool is_terminal() override {
            return false;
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
                case operators::binary_and:
                    result = (left_bool && right_bool);
                    break;
                case operators::binary_or:
                    result = (left_bool || right_bool);
                    break;
                default:
                    throw error::position(invalid_operator_exception, position, line);
            }

            return result;
        }

        /**
         * @brief Evaluates the binary operator to bool.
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

            if (left_value.type() == typeid(bool) && right_value.type() == typeid(bool)) {
                result = cast_bool(left_value, right_value);

            } else {
                throw error::position(operator_type_exception, position, line);
            }

            return result;
        }

        ~binary() override = default;
    };
}