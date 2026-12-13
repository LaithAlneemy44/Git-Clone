#include <gtest/gtest.h>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <array>
#include <utility>
#include <sys/wait.h>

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
    const auto[exit_code, output] = run(lit + " 2>&1 1>/dev/null");
    EXPECT_EQ(exit_code, 1);
    EXPECT_EQ(output, "No command given\nUse command: lit -h\n");
}
