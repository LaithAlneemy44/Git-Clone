#include "commands.h"
#include <filesystem> 
#include <iostream>     
#include <string>       
#include <system_error>  

int init(const std::filesystem::path& root, std::ostream& out, std::ostream& err) {
    const std::filesystem::path lit_dir = root / ".lit";
    if (std::filesystem::is_directory(lit_dir)) {
        err << "Repository already initialised\n";
        return 1;
    }
    
    const std::filesystem::path obj_dir = lit_dir / "objects";
    std::error_code ec;
    std::filesystem::create_directories(obj_dir, ec);
    if (ec) {
        err << "Repository initialisation failed\nError: " << ec.message() << "\n";
        return 1;
    }

    out << "Repository initialised successfully\n";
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
