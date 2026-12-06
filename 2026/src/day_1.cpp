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
    std::vector<int> list_1;
    auto compare_min  = [](std::pair<int, int> &a, std::pair<int, int> &b){return a.second < b.second;};
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(compare_min)> sorted_counts;
    auto compare_max  = [](std::pair<int, int> &a, std::pair<int, int> &b){return a.second > b.second;};
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(compare_max)> min_sorted_counts;
    std::regex number_extractor("([0-9]+)");
    std::smatch match;
    std::string content_copy = file_contents;
    std::map<int, std::pair<int, int>> counts = {};


    while (std::regex_search(content_copy, match, number_extractor))
    {
        auto val = std::stoi(match[0]);
        list_1.emplace_back(val);
        counts[val].first = val;
        counts[val].second++;
        content_copy = match.suffix();
    }

    for (auto &pair : counts){
        sorted_counts.push(pair.second);
        min_sorted_counts.push(pair.second);
    }
    int total = 1;
    int total_min = 1;
    for (int i = 0; i < 3; i++){
        auto top = sorted_counts.top();
        auto top_min = min_sorted_counts.top();
        std::cout << top.first << ", " << top.second << "\n";
        std::cout << top_min.first << ", " << top_min.second << "\n\n";
        
        sorted_counts.pop();
        min_sorted_counts.pop();
        total *= top.first;
        total_min *= top_min.first;
    }
    std::cout << "final total: " << total << std::endl;
    std::cout << "final min total: " << total_min << std::endl;
}