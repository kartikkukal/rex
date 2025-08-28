/**
 * @file error.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Formatted error functions.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <string>

#include "token.hpp"

namespace error {
    std::string at(char const* string, token::token token) {
        return (std::string(string) + " at (" + std::to_string(token.position)
         + ", " + std::to_string(token.line) + ")");
    }
    std::string position(char const* string, int position, int line) {
        return (std::string(string) + " at (" + std::to_string(position)
         + ", " + std::to_string(line) + ")");
    }
}