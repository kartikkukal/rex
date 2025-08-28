/**
 * @file flags.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Flag paring functions.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <stdint.h>
#include <vector>
#include <string>
#include <map>

/**
 * @brief Flag parser functions.
 * These functions parse the command-line flags 
 * provided to the program in a std::map
 */
namespace flags {
    const std::string flag_initializer = "--";
    
    /**
     * @brief Parse flags from main function arguements into vector
     * 
     * @param count The number of arguments
     * @param values The value of the arguements
     * @return std::vector<std::string> The arguements in a list
     */
    std::vector<std::string> parse(int count, char *values[]) {

        std::vector<std::string> arguements;

        for(int i = 0; i < count; i++) {
            std::string value(values[i]);
            arguements.push_back(value);
        }

        return arguements;
    }

    /**
     * @brief Parse flags and flag values into a std::map
     * 
     * @param list List of arguements of the program
     * @return std::map<std::string, std::string> Values of flags
     */
    std::map<std::string, std::string> flags(std::vector<std::string> list) {
        std::map<std::string, std::string> result;

        for(uint64_t i = 0; std::string value: list) {
            if(value.find(flag_initializer) == 0 && (i+1) < list.size()) {
                std::string trimmed = value.erase(0, 2);
                result[trimmed] = list[(i+1)];
            }
            i++;
        }

        return result;
    }

    /**
     * @brief Get the flag object
     * 
     * @param flags Map of flags and flag values
     * @param key Key of flag to get
     * @param default_value Default value if flag is not found
     * @return std::string The value of the flag
     */
    std::string get_flag(std::map<std::string, std::string> flags, std::string key, std::string default_value) {
        if(flags.count(key) != 1) {
            return default_value;
        }
        return flags[key];
    }
}