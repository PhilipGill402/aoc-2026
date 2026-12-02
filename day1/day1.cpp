#include <iostream>
#include <fstream>
#include <string>
#include <map>

bool greatest_cmp(std::pair<int, int>& a, std::pair<int, int>& b) {
    return a.second > b.second;
}

bool least_cmp(std::pair<int, int>& a, std::pair<int, int>& b) {
    return a.second < b.second;
}

void solve_part2(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    std::map<int, int> freq_table;
    while (getline(input_file, line)) {
        int num = stoi(line);
        
        try {
            freq_table[num]++;
        } catch (std::out_of_range &e) {
            freq_table.insert({num, 1});
        }
    }
    
    std::vector<std::pair<int, int>> vec;
    for (auto& itr : freq_table)
        vec.push_back(itr);

    std::sort(vec.begin(), vec.end(), least_cmp);
    
    int counter = 0;
    int result = 1;
    for (auto& itr : vec) {
        if (counter >= 3)
            break;

        std::cout << itr.first << ": " << itr.second << std::endl;
        result *= itr.first;
        ++counter;
    }

    std::cout << "Solution: " << result << std::endl;
}

void solve_part1(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    std::map<int, int> freq_table;
    while (getline(input_file, line)) {
        int num = stoi(line);
        
        try {
            freq_table[num]++;
        } catch (std::out_of_range &e) {
            freq_table.insert({num, 1});
        }
    }
    
    std::vector<std::pair<int, int>> vec;
    for (auto& itr : freq_table)
        vec.push_back(itr);

    std::sort(vec.begin(), vec.end(), greatest_cmp);
    
    int counter = 0;
    int result = 1;
    for (auto& itr : vec) {
        if (counter >= 3)
            break;

        std::cout << itr.first << ": " << itr.second << std::endl;
        result *= itr.first;
        ++counter;
    }

    std::cout << "Solution: " << result << std::endl;
}

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string path(argv[i]);
        std::cout << "--- " << path << " ---\n";
        solve_part1(path);
        solve_part2(path);
    }
}
