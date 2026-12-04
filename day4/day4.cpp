#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <queue>
#include <format>
#include <regex>

static std::string colors("roygbv");

static bool check_pattern(std::string line, std::string pattern) {
    std::string formatted_pattern = std::format("^({})+", pattern);
    
    size_t i = 0;
    for (i = 0; i < pattern.length(); ++i) {
        formatted_pattern += "(";
        formatted_pattern += pattern[i];
    }

    for (; i > 0; --i) {
        formatted_pattern += ")?";
    }

    std::cout << formatted_pattern << std::endl;
    
    std::regex rgx(formatted_pattern);
            
    if (std::regex_match(line, rgx)) {
        //std::cout << "Matched line: " << line << std::endl;
        //std::cout << formatted_pattern << std::endl;
        return true;
    }

    return false;
}

static bool matches_pattern(std::string line, std::string pattern) {
    for (size_t i = 0; i < line.length(); ++i) {
        if (pattern[i % pattern.length()] == '?')
            pattern[i % pattern.length()] = line[i];

        if (line[i] != '?' && line[i] != pattern[i % pattern.length()]) {
            return false;
        }
    }

    return true;
}

static void vector_print(std::vector<std::string>& vec) {
    std::cout << "<";
    for (std::string str : vec) {
        std::cout << str << ", ";
    }

    std::cout << ">" << std::endl;
}

void solve_part2(std::string path) {
    std::ifstream input_file(path);
    std::string total_line;
    std::string line;
    int result = 0;
    while (getline(input_file, line)) {
        line.erase(std::remove(line.begin(), line.end(), '\n'), line.end()); // strip newline
        total_line += line; 
    }

    std::string pattern;
    for (size_t i = 0; i < total_line.length(); ++i) {
        pattern += total_line[i];
        if (matches_pattern(total_line, pattern)) {
            result = i + 1;
            break;
        }
    }
    
    std::cout << "Part 2 Solution: " << result << std::endl;
}

void solve_part1(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    int result = 0;
    while (getline(input_file, line)) {
        std::string pattern;
        for (size_t i = 0; i < line.length(); ++i) {
            pattern += line[i];
            if (matches_pattern(line, pattern)) {
                result += (i + 1);
                break;
            }
        } 
    }

    std::cout << "Part 1 Solution: " << result << std::endl;
}

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string path(argv[i]);
        std::cout << "--- " << path << " ---\n";
        solve_part1(path);
        solve_part2(path);
    }
}
