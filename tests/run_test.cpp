#include <gtest/gtest.h> 
#include <stdlib.h>       
#include <array>          
#include <cstdio>         
#include <iterator>       
#include <sstream>        
#include <stdexcept>     
#include <string>         
#include <utility>       
#include "output.h"

using RunResult = std::pair<int, std::string>;

RunResult run(const std::string& command) {
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        throw std::runtime_error("popen failed");
    }

    std::string output;
    std::array<char, 256> buffer;
    size_t n;
    while ((n = fread(buffer.data(), 1, buffer.size(), pipe)) > 0) {
        output.append(buffer.data(), n);
    }

    const int status = pclose(pipe);
    if (!WIFEXITED(status)) {
        throw std::runtime_error("process did not exit normally");
    }

    return {WEXITSTATUS(status), std::move(output)};
}

const std::string& lit = LIT_PATH;

TEST(Run, EmptyCommand) {
    std::ostringstream expected;
    printEmptyCommand(expected);
    const auto[exit_code, output] = run(lit + " 2>&1 1>/dev/null");
    EXPECT_EQ(exit_code, 1);
    EXPECT_EQ(output, expected.str());
}

TEST(Run, InvalidCommand) {
    const std::string& command = "comit";
    std::ostringstream expected;
    printInvalidCommand(expected, command);
    const auto[exit_code, output] = run(lit + " " + command + " 2>&1 1>/dev/null");
    EXPECT_EQ(exit_code, 1);
    EXPECT_EQ(output, expected.str());
}

TEST(Run, HelpCommand) {
    const std::string& command = "-h";
    std::ostringstream expected;
    printHelp(expected);
    const auto[exit_code, output] = run(lit + " " + command + " 2>/dev/null");
    EXPECT_EQ(exit_code, 0);
    EXPECT_EQ(output, expected.str());
}

TEST(Run, InitCommand) {
    const std::string& command = "init";
    
}