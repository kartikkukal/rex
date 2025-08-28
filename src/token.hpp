/**
 * @file token.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Contains all valid tokens.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <stdint.h>
#include <string>

/**
 * @brief Contains the token constants and classes.
 */
namespace token {
    const std::string identifier_characters = "abcdefghijlkmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_";
    const std::string operator_symbols = "<>=!+-*/%&|^";
    const std::string numeric_characters = "0123456789.";
    const std::string punctuator_symbols = "()[]{};,";
    const std::string interpolators = "'\"`";
    const std::string whitespace = "     \n\r";

    /**
     * @brief Category types of tokens.
     */
    enum class category {
        keywords,
        identifier,
        operators,
        punctuator,
        numeric,
        string,
        none
    };

    /**
     * @brief Holds the value, category, position and line number of the token.
     */
    class token {
    public:
        std::string name;
        category type;
        int position;
        int line;

        token()
            : name("")
            , type(category::none)
            , position(-1)
            , line(-1)
        {};

        token(std::string name, category type, int position, int line)
            : name(name)
            , type(type)
            , position(position)
            , line(line)
        {};
    };

    const std::string keyword_let = "let";
    const std::string keyword_if = "if";
    const std::string keyword_else_if = "else if";
    const std::string keyword_else = "else";
    const std::string keyword_return = "return";
    const std::string keyword_while = "while";

    const std::string operator_add = "+";
    const std::string operator_subtract = "-";
    const std::string operator_multiply = "*";
    const std::string operator_divide = "/";
    const std::string operator_modulus = "%";

    const std::string operator_equal_add = "+=";
    const std::string operator_equal_subtract = "-=";
    const std::string operator_equal_multiply = "*=";
    const std::string operator_equal_divide = "/=";
    const std::string operator_equal_modulus = "%=";

    const std::string operator_not = "!";
    const std::string operator_equal = "=";
    const std::string operator_not_equal = "!=";
    const std::string operator_equal_to = "==";
    const std::string operator_greater_than = ">";
    const std::string operator_greater_or_equal = ">=";
    const std::string operator_smaller_than = "<";
    const std::string operator_smaller_or_equal = "<=";

    const std::string operator_and = "&&";
    const std::string operator_or = "||";

    const std::string punctuator_round_open = "(";
    const std::string punctuator_round_close = ")";
    const std::string punctuator_square_open = "[";
    const std::string punctuator_square_close = "]";
    const std::string punctuator_curly_open = "{";
    const std::string punctuator_curly_close = "}";
    const std::string punctuator_comma = ",";
    const std::string punctuator_semicolon = ";";
}