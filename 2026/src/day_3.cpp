#include "file_loading.h"
#include <set>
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
    square_count = 0;
    int forward, right;
    std::set<std::pair<size_t, size_t>> used;

    for (int i = 0; i < forest_size; i++) {
        for (int j = 0; j < forest_size; j++) {
            if (forest.at(i).at(j) != '#')
                continue;

            for (int i2 = i; i2 < forest_size; i2++) {
                used.clear();
                used.insert({i, j});
                for (int j2 = j + 1; j2 < forest_size; j2++) {
                    if (forest.at(i2).at(j2) != '#' || used.contains({i2, j2}))
                        continue;
                    used.insert({i2, j2});
                    forward = j2 - j;
                    right = i2 - i;
                    if (j - right < 0)
                        continue;
                    if (i + forward >= forest_size)
                        continue;
                    if (i2 + forward >= forest_size)
                        continue;
                    if (j2 - right < 0)
                        continue;
                    if (forest.at(i2 + forward).at(j2 - right) != '#')
                        continue;
                    if (forest.at(i + forward).at(j - right) != '#')
                        continue;
                    used.insert({i2 + forward, j2 - right});
                    used.insert({i + forward, j2 - right});
                    square_count++;
                }
            }
        }
    }
    std::cout << "part 2: " << square_count << "\n";
}
