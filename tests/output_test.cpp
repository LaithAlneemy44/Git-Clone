#include <gtest/gtest.h>
#include <sstream>
#include "output.h"

using namespace std;

TEST(Output, EmptyCommand) {
    ostringstream result;
    printEmptyCommand(result);
    EXPECT_EQ(result.str(), "No command given\nUse command: \"lit -h\" for help\n");
}

TEST(Output, InvalidCommand) {
    ostringstream result;
    const string& command = "comit";
    printInvalidCommand(result, command);
    EXPECT_EQ(result.str(), "Invalid command \"" + command + "\" \nUse command: \"lit -h\" for help\n");
}

TEST(Output, HelpOffer) {
    ostringstream result;
    printHelpOffer(result);
    EXPECT_EQ(result.str(), "Use command: \"lit -h\" for help\n");
}

TEST(Output, Help) {
    ostringstream result;
    printHelp(result);
    EXPECT_EQ(result.str(), "usage: lit [-h] <command> [<args>]\nCommon Lit commands:\n\n    init    Create an empty Lit repository\n    add     Add file contents to index\n    commit  Record changes to repository\n");
}

