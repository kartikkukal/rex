/**
 * @file main.cpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Main file.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#include <iostream>
#include <vector>

#include "runner.hpp"
#include "flags.hpp"
#include "read.hpp"

int main(int argc, char *argv[]) {

    auto flags = flags::flags(flags::parse(argc, argv));
    auto name = flags::get_flag(flags, "input", "");
    if (name == "") {
        std::cout << "Input file using '--input' flag." << std::endl;
    }

    auto contents = read::read_file_lines(name);
    auto tokens = runner::run_lexer(contents);

    if (flags::get_flag(flags, "debug", "false") == "true") {
        lexer::debug_output_tokens(tokens);
    }

    auto program = runner::run_parser(tokens);
    runner::run_program(program);

    return 0;
}