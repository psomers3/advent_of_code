#include "file_loading.h"
#include <string>
#include <vector>
#include <regex>
#include <map>
#include <queue>

int main(int argc, char *argv[])
{
    std::string file_path = get_file(argc, argv);
    std::string file_contents = get_file_as_string(file_path);
    //roygbv
    std::map<char, int> waypoints = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    int dist = 0;
    char current = 'r';
    char next;
    int diff;
    for (int i = 0; i < file_contents.size(); i++ ){
        next = file_contents[i];
        diff = waypoints[next] - waypoints[current];
        if (diff <= 0)
            dist += 6 + diff;
        else
            dist += diff; 
        current = next;
    }
    std::cout << "total dist: " << dist << "\n";
}