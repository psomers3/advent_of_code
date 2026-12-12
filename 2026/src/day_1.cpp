#include "file_loading.h"
#include <map>
#include <queue>
#include <regex>
#include <set>
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
    std::string file_path = get_file(argc, argv);
    std::string file_contents = get_file_as_string(file_path);
    std::vector<int> list_1;
    auto compare_min = [](const std::pair<int, int> &a, const std::pair<int, int> &b) {
        return a.second <= b.second;
    };
    std::set<std::pair<int, int>, decltype(compare_min)> sorted_counts;
    auto compare_max = [](const std::pair<int, int> &a, const std::pair<int, int> &b) {
        return a.second >= b.second;
    };
    std::set<std::pair<int, int>, decltype(compare_max)> min_sorted_counts;
    std::regex number_extractor("([0-9]+)");
    std::smatch match;
    std::string content_copy = file_contents;
    std::map<int, std::pair<int, int>> counts = {};

    while (std::regex_search(content_copy, match, number_extractor)) {
        auto val = std::stoi(match[0]);
        list_1.emplace_back(val);
        counts[val].first = val;
        counts[val].second++;
        content_copy = match.suffix();
    }
    int num_top = 3;
    for (auto &pair : counts) {
        sorted_counts.insert(pair.second);
        min_sorted_counts.insert(pair.second);
        if (sorted_counts.size() > num_top) {
            sorted_counts.erase(sorted_counts.begin());
            min_sorted_counts.erase(min_sorted_counts.begin());
        }
    }
    int total = 1;
    int total_min = 1;
    for (int i = 0; i < num_top; i++) {
        auto top = *sorted_counts.rbegin();
        sorted_counts.erase(std::prev(sorted_counts.end()));
        auto top_min = *min_sorted_counts.rbegin();
        min_sorted_counts.erase(std::prev(min_sorted_counts.end()));
        std::cout << top.first << ", " << top.second << "\n";
        std::cout << top_min.first << ", " << top_min.second << "\n\n";
        total *= top.first;
        total_min *= top_min.first;
    }
    std::cout << "final total: " << total << std::endl;
    std::cout << "final min total: " << total_min << std::endl;
}