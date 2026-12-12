#include "file_loading.h"
#include <vector>
#include <stdexcept>
#include <cstdlib>

std::string get_file(int argc, char* argv[]){
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.size() == 0){
        std::cout << "need a file input :(\n";
        exit(0);
    }

    // Use the last argument so `bazel run //YEAR:day_N -- other.txt` overrides
    // the default input that Bazel passes first.
    std::string input_file = args.back();
    // `bazel run` executes from the runfiles tree; resolve paths the user typed
    // relative to the directory they ran the command from.
    const char* user_dir = std::getenv("BUILD_WORKING_DIRECTORY");
    if (user_dir != nullptr && args.size() > 1 && !input_file.empty() && input_file[0] != '/'){
        input_file = std::string(user_dir) + "/" + input_file;
    }
    std::cout <<"got file: "<< input_file << std::endl;
    return input_file;
}


std::string get_file_as_string(std::string filename){
    std::ifstream infile(filename);
    if (!infile.good()){
        std::cout << "file not found: " << filename << std::endl; 
        std::throw_with_nested(std::invalid_argument("file not found: " + filename ));
    }
    std::string str;
    infile.seekg(0, std::ios::end);   
    str.reserve(infile.tellg());
    infile.seekg(0, std::ios::beg);

    str.assign((std::istreambuf_iterator<char>(infile)),
                std::istreambuf_iterator<char>());
    return str;
}