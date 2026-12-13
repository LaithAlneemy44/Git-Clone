#include "output.h"

// void printHelp() {
//     //Prints commands when -h is given
// }

void printHelpOffer(ostream& out) {
    out << "Use command: lit -h\n";
}

// void printInvalidCommand() {
//     //Prints that there was an invalid command and offers help command;
//     printHelpOffer();
// }

void printEmptyCommand(ostream& out) {
    out << "No command given\n";
    printHelpOffer(out);
}