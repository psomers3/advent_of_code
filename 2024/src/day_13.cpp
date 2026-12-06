#include "file_loading.h"
#include <string>
#include <vector>
#include <regex>
#include <map>
#include <set>
#include <ranges>

typedef std::tuple<int, int, int> Button;
typedef std::tuple<int, int> Position;

void play_game(std::string game_text, long &total, long offset)
{
    std::regex button_A_re("Button A: X\\+([0-9]+), Y\\+([0-9]+)\n");
    std::regex button_B_re("Button B: X\\+([0-9]+), Y\\+([0-9]+)\n");
    std::regex final_pos_re("Prize: X=([0-9]+), Y=([0-9]+)\n");
    std::tuple<int, int> final_pos;
    long cost = 0;
    std::smatch match;
    std::regex_search(game_text, match, button_A_re);
    Button a_button = {std::stoi(match[1].str()), std::stoi(match[2].str()), 3};
    std::regex_search(game_text, match, button_B_re);
    Button b_button = {std::stoi(match[1].str()), std::stoi(match[2].str()), 1};
    std::regex_search(game_text, match, final_pos_re);
    final_pos = {std::stoi(match[1].str()), std::stoi(match[2].str())};
    std::map<Position, long> positions_cost;
    std::map<Position, long> new_positions;
    std::vector<long> final_options;

    positions_cost[{std::get<0>(a_button), std::get<1>(a_button)}] = 3;
    positions_cost[{std::get<0>(b_button), std::get<1>(b_button)}] = 1;
    long new_x, new_y = 0;
    long goal_x = std::get<0>(final_pos) + offset;
    long goal_y = std::get<1>(final_pos) + offset;
    long new_cost = 0;
    
    while (positions_cost.size() > 0)
    {
        for (auto &key_val : positions_cost)
        {
            for (auto button : {a_button, b_button})
            {
                new_x = std::get<0>(key_val.first) + std::get<0>(button);
                new_y = std::get<1>(key_val.first) + std::get<1>(button);
                new_cost = key_val.second + std::get<2>(button);
                if (new_x < goal_x && new_y < goal_y){
                    new_positions[{new_x, new_y}] = new_cost;
                    continue;
                }
                if (goal_x % new_x  == 0 && goal_y % new_y == 0){
                    final_options.push_back(new_cost * (goal_x/new_x));
                    continue;
                }
                if (new_x == goal_x && new_y == goal_y){
                    final_options.push_back(new_cost);
                    continue;
                }                
            }
        }
        positions_cost.clear();
        positions_cost = new_positions;
        new_positions.clear();
    }
    if (final_options.size() != 0) {
        total += *std::ranges::min_element(final_options);
    }
}

int main(int argc, char *argv[])
{
    std::string file_path = get_file(argc, argv);
    std::string file_contents = get_file_as_string(file_path);
    file_contents += '\n';
    std::vector<std::string> games;
    long total_part_1 = 0;
    long total_part_2 = 0;
    std::smatch match;
    std::string content_copy = file_contents;
    std::regex game_extractor_re("Button A.*\n.*\n.*\n");

    while (std::regex_search(content_copy, match, game_extractor_re))
    {
        play_game(match.str(), total_part_1, 0);
        // play_game(match.str(), total_part_2, 10000000000000);
        content_copy = match.suffix();
    }

    std::cout << "total part 1: " << total_part_1 << std::endl;
    std::cout << "total part 2: " << total_part_2 << std::endl;
}