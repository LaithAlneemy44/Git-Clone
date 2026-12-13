#include <gtest/gtest.h>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <array>
#include <utility>
#include <sys/wait.h>
#include "output.h"

using namespace std;
using RunResult = pair<int, string>;

RunResult run(const string& command) {
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        throw runtime_error("popen failed");
    }

    string output;
    array<char, 256> buffer;
    size_t n;
    while ((n = fread(buffer.data(), 1, buffer.size(), pipe)) > 0) {
        output.append(buffer.data(), n);
    }

    const int status = pclose(pipe);
    if (!WIFEXITED(status)) {
        throw runtime_error("process did not exit normally");
    }

    return {WEXITSTATUS(status), move(output)};
}

const string lit = LIT_PATH;

TEST(Run, EmptyCommand) {
    ostringstream expected;
    printEmptyCommand(expected);
    const auto[exit_code, output] = run(lit + " 2>&1 1>/dev/null");
    EXPECT_EQ(exit_code, 1);
    EXPECT_EQ(output, expected.str());
}

TEST(Run, InvalidCommand) {
    const string& command = "comit";
    ostringstream expected;
    printInvalidCommand(expected, command);
    const auto[exit_code, output] = run(lit + " " + command + " 2>&1 1>/dev/null");
    EXPECT_EQ(exit_code, 1);
    EXPECT_EQ(output, expected.str());
}

TEST(Run, HelpCommand) {
    const string& command = "-h";
    ostringstream expected;
    printHelp(expected);
    const auto[exit_code, output] = run(lit + " " + command + " 2>/dev/null");
    EXPECT_EQ(exit_code, 0);
    EXPECT_EQ(output, expected.str());
}