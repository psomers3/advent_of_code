#include "file_loading.h"
#include <map>
#include <string>

int main(int argc, char *argv[])
{
    std::string file_path = get_file(argc, argv);
    std::string file_contents = get_file_as_string(file_path);
    std::map<char, std::pair<int, int>> waypoints = {{'r', {0, 0}}, {'o', {0, 1}}, {'y', {0, 2}},
                                                     {'g', {0, 3}}, {'b', {0, 4}}, {'v', {0, 5}}};
    int dist = 0;
    char current = 'r';
    char next;
    int diff;

    for (int i = 0; i < file_contents.size(); i++) {
        next = file_contents[i];
        waypoints[next].first++;
        diff = waypoints[next].second - waypoints[current].second;
        if (diff <= 0)
            dist += 6 + diff;
        else
            dist += diff;
        current = next;
    }
    std::cout << "part 1 total dist: " << dist << "\n";
    current = 'r';
    dist = 0;
    for (char next : "rvbgyo") {
        if (waypoints[next].first == 0)
            continue;
        diff = waypoints[next].second - waypoints[current].second;
        if (diff <= 0)
            dist += 6 + diff;
        else
            dist += diff;
        dist += (waypoints[next].first - 1) * 6;
        current = next;
    }
    std::cout << "part 2 total dist: " << dist << "\n";
}