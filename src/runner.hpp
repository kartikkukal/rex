/**
 * @file runner.hpp
 * @author Kartik Kukal (kartikkukal@gmail.com)
 * @brief Functions to run the program.
 * @version 1.0
 * @date 2023-10-16
 * 
 * @copyright Copyright (c) 2023
 */

#pragma once

#include <stdint.h>
#include <iostream>

#include "ast/statements.hpp"
#include "parser/parser.hpp"
#include "lexer.hpp"

/**
 * @brief Runs lexer, parser and evaluates a file.
 */
namespace runner {

    /**
     * @brief Runs the lexer on the file.
     * 
     * @param file Lines of the file as a vector.
     * @return std::vector<token::token>
     */
    auto run_lexer(std::vector<std::string> file) {
        try {
            std::vector<token::token> parsed;
            for (uint64_t number = 1; auto line : file) {

                auto tokens = lexer::parse(line, number);
                parsed.insert(parsed.end(), tokens.begin(), tokens.end());

                number += 1;
            }
            return parsed;
        } catch (std::string exception) {
            std::cerr << "Encountered error while running lexer: " << exception << std::endl;

        } catch (...) {
            std::cerr << "Encountered error while running lexer!" << std::endl;
        }
        return std::vector<token::token>();
    }

    /**
     * @brief Parses the tokens into statements.
     * 
     * @param tokens Tokens as a vector.
     * @return ast::block*
     */
    auto run_parser(std::vector<token::token> tokens) {
        std::pair<ast::block*, uint64_t> parsed;
        try {
            parsed = parser::parse_statements(tokens);
            return parsed.first;

        } catch(std::string exception) {
            std::cerr << "Encountered error while running parser: " << exception << std::endl;
            delete parsed.first;

        } catch (...) {
            std::cerr << "Encountered error while running parser!" << std::endl;
            delete parsed.first;
        }
        return (ast::block*) nullptr;
    }

    /**
     * @brief Runs the program and frees the memory.
     * 
     * @param program ast::block*
     */
    void run_program(ast::block* program) {
        ast::scope* scope = nullptr;
        try {
            scope = new ast::scope();

            program->run(scope);

            scope->debug_dump_scopes();

            delete program;
            delete scope;

        } catch(std::string exception) {
            std::cerr << "Encountered error while evaluating program: " << exception << std::endl;
            delete program;
            delete scope;

        } catch(std::exception &e) {
            std::cerr << "Encountered error while evaluating program: " << e.what() << std::endl;
            delete program;
            delete scope;

        } catch(const char* exception) {
            std::cerr << "Encountered error while evaluating program: " << exception << std::endl;
            delete program;
            delete scope;

        } catch(...) {
            std::cerr << "Encountered error while evaluating program!" << std::endl;
            delete program;
            delete scope;
        }
    }
}
