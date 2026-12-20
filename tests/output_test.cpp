#include <gtest/gtest.h>
#include <sstream>      
#include <string>        
#include "output.h"      

TEST(Output, EmptyCommand) {
    std::ostringstream result;
    printEmptyCommand(result);
    EXPECT_EQ(result.str(), "No command given\nUse command: \"lit -h\" for help\n");
}

TEST(Output, InvalidCommand) {
    std::ostringstream result;
    const std::string command = "comit";
    printInvalidCommand(result, command);
    EXPECT_EQ(result.str(), "Invalid command \"" + command + "\" \nUse command: \"lit -h\" for help\n");
}

TEST(Output, HelpOffer) {
    std::ostringstream result;
    printHelpOffer(result);
    EXPECT_EQ(result.str(), "Use command: \"lit -h\" for help\n");
}

TEST(Output, Help) {
    std::ostringstream result;
    printHelp(result);
    EXPECT_EQ(result.str(), "usage: lit [-h] <command> [<args>]\nCommon Lit commands:\n    init    Create an empty Lit repository\n    add     Add file contents to index\n    commit  Record changes to repository\n");
}

