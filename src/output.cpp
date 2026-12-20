#include "output.h"
#include <iostream>
#include <string_view>

void printHelp(std::ostream& out) {
    out << "usage: lit [-h] <command> [<args>]\n";
    out << "Common Lit commands:\n";
    out << "    init    Create an empty Lit repository\n";
    out << "    add     Add file contents to index\n";
    out << "    commit  Record changes to repository\n";
}

void printHelpOffer(std::ostream& out) {
    out << "Use command: \"lit -h\" for help\n";
}

void printInvalidCommand(std::ostream& out, const std::string_view& command) {
    out << "Invalid command \"" << command << "\" \n";
    printHelpOffer(out);
}

void printEmptyCommand(std::ostream& out) {
    out << "No command given\n";
    printHelpOffer(out);
}