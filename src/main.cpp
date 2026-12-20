#include <iostream>
#include "output.h"
#include <string>
#include <string_view>
#include <filesystem>
#include "commands.h"
// #include <sodium.h>
// #include <unordered_map>

// int init();
// void add();
// void commit();

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printEmptyCommand(std::cerr);
        return 1;
    }
    
    const std::string_view command = argv[1];
    if (command == "-h") {
        printHelp(std::cout);
    }
    
    else if (command == "init") {
        std::error_code ec;
        const std::filesystem::path root = (argc > 2) ? argv[2] : std::filesystem::current_path(ec);
        if (ec) {
            std::cerr << "Error finding path to execute init\nError: " << ec.message() << "\n";
            return 1;
        }

        return init(root, std::cout, std::cerr);
    }
    
    // else if (command == "add") {
    //     add();
    // }
    
    // else if (command == "commit") {
    //     commit();
    // }
        
    else {
        printInvalidCommand(std::cerr, command);
        return 1;
    }
    
    return 0;
}


// void add() {
//     const string normal_mode = "100644 ";
//     ifstream index_read(".gitclone/index");
//     unordered_map<string, string> path_to_line;
//     string line;
//     while (getline(index_read, line)) {
//         const string path = line.substr(line.rfind(' ') + 1);
//         path_to_line[path] = line;
//     }
   
//     for (int i = 2; i < argc; ++i) {
//         const string path = argv[i];
//         ifstream current_file(path, ios::binary);
//         //Hash function not implemented just there for visuals
//         path_to_line[path] = normal_mode + hash(current_file) + " " + path;
//     }
    
//     ofstream index_write(".gitclone/index", ios::trunc);
//     for (const auto& [path, line] : path_to_line) {
//         index_write << line << endl;
//     }
// }

// void commit() {
    
// }
