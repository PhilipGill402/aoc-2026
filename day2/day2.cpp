#include <iostream>
#include <fstream>
#include <string>
#include <map>

static std::map<char, int> idx_map = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};

static size_t calculate_distance(size_t curr_pos, char c) {
    size_t waypoint_pos = idx_map[c];
    
    if (curr_pos < waypoint_pos) {
        return waypoint_pos - curr_pos;
    } else {
        return (6 - curr_pos) + waypoint_pos;
    }
}

void solve_part2(std::string path) {
    std::ifstream input_file(path);
    std::string program;
    while (getline(input_file, program)) {
        std::map<char, int> freq_map;
        for (char step : program) {
            try {
                ++freq_map[step];
            } catch (std::out_of_range& e) {
                freq_map.insert({step, 1});
            }
        }
        
        size_t pos = 0;
        size_t steps = 0;

        for (size_t i = 0; i < program.length(); ++i) {
            size_t max_distance = 0;
            char max_char = '\0';
            for (auto& itr : freq_map) {
                if (itr.second <= 0)
                    continue;
                
                size_t dist = calculate_distance(pos, itr.first);
                if (dist > max_distance) {
                    max_distance = dist;
                    max_char = itr.first;
                }
            }

            --freq_map[max_char];
            steps += max_distance;
            pos = (pos + max_distance) % 6;
        }

        std::cout << "Part 2 Solution: " << steps << std::endl;
    }
    
}

void solve_part1(std::string path) {
    std::ifstream input_file(path);
    std::string program;
    while (getline(input_file, program)) {
        size_t pos = 0;
        size_t steps = 0;
        
        for (char step : program) {
            size_t next_pos = idx_map[step];
            if (pos < next_pos) {
                steps += next_pos - pos;
                pos = next_pos;
            } else {
                steps += 6 - pos;
                pos = 0;
                steps += next_pos - pos;
                pos = next_pos;
            }
        }

        std::cout << "Part 1 Solution: " << steps << std::endl;
    }
}

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string path(argv[i]);
        std::cout << "--- " << path << " ---\n";
        solve_part1(path);
        solve_part2(path);
    }
}
