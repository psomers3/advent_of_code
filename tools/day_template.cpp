#include "file_loading.h"
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
    std::string file_path = get_file(argc, argv);
    std::string file_contents = get_file_as_string(file_path);

    std::cout << "part 1: " << "\n";
    std::cout << "part 2: " << "\n";
}
