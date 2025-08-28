/**
 * @file operator.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Parses operators.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include "../operators/arithmetic.hpp"
#include "../operators/relational.hpp"
#include "../operators/binary.hpp"
#include "../operators/unary.hpp"
#include "../error.hpp"

namespace parser {

    char const* invalid_operator_exception = "encoutered invalid operator";

    /**
     * @brief Parses token into operator pointer.
     * 
     * @param token Token to parse
     * @return ast::node*
     */
    ast::node* parse_operator(token::token token) {
        ast::node* result;

        auto arithmetic = [&](operators::arithmetic::operators value, bool augmented) {
            result = new operators::arithmetic(token, value, augmented);
        };
        auto relational = [&](operators::relational::operators value) {
            result = new operators::relational(token, value);
        };
        auto binary = [&](operators::binary::operators value) {
            result = new operators::binary(token, value);
        };
        auto unary = [&](operators::unary::operators value) {
            result = new operators::unary(token, value);
        };

        if (token.name == token::operator_add) {
            arithmetic(operators::arithmetic::operators::add, false);

        } else if(token.name == token::operator_subtract) {
            arithmetic(operators::arithmetic::operators::subtract, false);

        } else if(token.name == token::operator_multiply) {
            arithmetic(operators::arithmetic::operators::multiply, false);

        } else if(token.name == token::operator_divide) {
            arithmetic(operators::arithmetic::operators::divide, false);

        } else if(token.name == token::operator_modulus) {
            arithmetic(operators::arithmetic::operators::modulus, false);

        } else if (token.name == token::operator_equal_add) {
            arithmetic(operators::arithmetic::operators::add, true);

        } else if(token.name == token::operator_equal_subtract) {
            arithmetic(operators::arithmetic::operators::subtract, true);

        } else if(token.name == token::operator_equal_multiply) {
            arithmetic(operators::arithmetic::operators::multiply, true);

        } else if(token.name == token::operator_equal_divide) {
            arithmetic(operators::arithmetic::operators::divide, true);

        } else if(token.name == token::operator_equal_modulus) {
            arithmetic(operators::arithmetic::operators::modulus, true);

        } else if(token.name == token::operator_equal) {
            return new operators::equal(token);

        } else if(token.name == token::operator_equal_to) {
            relational(operators::relational::operators::equal_to);

        } else if(token.name == token::operator_not_equal) {
            relational(operators::relational::operators::not_equal);

        } else if(token.name == token::operator_greater_than) {
            relational(operators::relational::operators::greater_than);
            
        } else if(token.name == token::operator_greater_or_equal) {
            relational(operators::relational::operators::greater_or_equal);
            
        } else if(token.name == token::operator_smaller_than) {
            relational(operators::relational::operators::smaller_than);
            
        } else if(token.name == token::operator_smaller_or_equal) {
            relational(operators::relational::operators::smaller_or_equal);
            
        } else if(token.name == token::operator_and) {
            binary(operators::binary::operators::binary_and);
            
        } else if(token.name == token::operator_or) {
            binary(operators::binary::operators::binary_or);
            
        } else if(token.name == token::operator_not) {
            unary(operators::unary::operators::unary_not);
            
        } else {
            throw error::at(invalid_operator_exception, token);
        }

        return result;
    }
}