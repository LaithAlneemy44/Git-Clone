#include "output.h"

void printHelp(ostream& out) {
    out << "usage: lit [-h] <command> [<args>]\n";
    out << "Common Lit commands:\n\n";
    out << "    init    Create an empty Lit repository\n";
    out << "    add     Add file contents to index\n";
    out << "    commit  Record changes to repository\n";
}

void printHelpOffer(ostream& out) {
    out << "Use command: \"lit -h\" for help\n";
}

void printInvalidCommand(ostream& out, const string& command) {
    out << "Invalid command \"" << command << "\" \n";
    printHelpOffer(out);
}

void printEmptyCommand(ostream& out) {
    out << "No command given\n";
    printHelpOffer(out);
}