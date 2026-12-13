#include <gtest/gtest.h>
#include <sstream>
#include "output.h"

using namespace std;

TEST(Output, EmptyCommand) {
    ostringstream result;
    printEmptyCommand(result);
    EXPECT_EQ(result.str(), "No command given\nUse command: lit -h\n");
}

TEST(Output, HelpOffer) {
    ostringstream result;
    printHelpOffer(result);
    EXPECT_EQ(result.str(), "Use command: lit -h\n");
}

