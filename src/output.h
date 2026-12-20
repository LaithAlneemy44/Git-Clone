#pragma once
#include <iosfwd>
#include <string>

void printHelp(std::ostream& out);
void printHelpOffer(std::ostream& out);
void printInvalidCommand(std::ostream& out, const std::string_view& command);
void printEmptyCommand(std::ostream& out);

