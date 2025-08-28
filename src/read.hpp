/**
 * @file read.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Filesystem reading function.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

/**
 * @brief File system reading functions.
 */
namespace read {
    /**
     * @brief Reads file into std::vector as lines.
     * 
     * @param file_path Path of the file to read.
     * @return std::vector<std::string>
     */
    std::vector<std::string> read_file_lines(std::string file_path) {

        std::vector<std::string> lines;
        std::ifstream file_read;

        file_read.open(file_path, std::ios::in);

        std::string line;
        while(getline(file_read, line)) {
            lines.push_back(line);
        }

        return lines;
    }
}