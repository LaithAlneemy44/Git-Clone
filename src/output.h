#pragma once
#include <iostream>
#include <string>

using namespace std;

void printHelp(ostream& out);
void printHelpOffer(ostream& out);
void printInvalidCommand(ostream& out, const string& command);
void printEmptyCommand(ostream& out);

