#include "file_loading.h"
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
    std::string file_path = get_file(argc, argv);
    std::string file_contents = get_file_as_string(file_path);
    std::vector<std::vector<char>> forest;
    std::vector<char> line;
    for (char &c : file_contents) {
        line.push_back(c);
        if (c == '\n') {
            forest.push_back(line);
            line.clear();
        }
    }
    forest.push_back(line);

    size_t square_count = 0;
    size_t i2, j2;
    size_t forest_size = forest.size();
    for (size_t i = 0; i < forest_size; i++) {
        for (size_t j = 0; j < forest_size; j++) {
            if (forest.at(i).at(j) != '#')
                continue;
            for (size_t offset = 1; (i + offset < forest_size) && (j + offset < forest_size);
                 offset++) {
                i2 = i + offset;
                j2 = j + offset;
                if (forest.at(i2).at(j2) != '#')
                    continue;
                if (forest.at(i).at(j2) != '#')
                    continue;
                if (forest.at(i2).at(j) != '#')
                    continue;
                square_count++;
            }
        }
    }

    std::cout << "forest size: " << forest.size() << "\n";
    std::cout << "part 1: " << square_count << "\n";
}
