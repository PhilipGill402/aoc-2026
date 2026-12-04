#include <iostream>
#include <fstream>
#include <string>
#include <map>

static bool check_square(const std::vector<std::string>& grid, int start_line, int start_char, std::pair<int, int> square_size) {
    // first check
    start_line += square_size.second;
    start_char += square_size.first;
    
    if (start_line >= grid.size())
        return false;

    if (start_char >= grid[start_line].length())
        return false;

    if (grid[start_line][start_char] != '#')
        return false;

    // second check
    start_line += square_size.first;
    start_char -= square_size.second;
    
    if (start_char < 0)
        return false;

    if (start_line >= grid.size())
        return false;

    if (grid[start_line][start_char] != '#')
        return false;


    // third check
    start_line -= square_size.second;
    start_char -= square_size.first;

    if (start_char < 0)
        return false;

    if (start_line < 0)
        return false;

    if (grid[start_line][start_char] != '#')
        return false;

    // fourth check
    start_line -= square_size.first;
    start_char += square_size.second;

    if (start_line < 0)
        return false;

    if (start_char >= grid[start_line].length())
        return false;
    
    if (grid[start_line][start_char] != '#')
        return false;
    
    return true;
}

void solve_part2(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    std::vector<std::string> grid; 
    while (getline(input_file, line))
        grid.push_back(line);
    
    int count = 0;
    for (int line = 0; line < grid.size(); ++line) {
        for (int c = 0; c < grid[line].length(); ++c) {
            if (grid[line][c] == '#') {
                for (int y_diff = 0; line + y_diff < grid.size(); ++y_diff) {
                    for (int x_diff = 1; c + x_diff < grid[line].length(); ++x_diff) {
                        std::pair<int, int> square_size = { x_diff, y_diff };
                        if (check_square(grid, line, c, square_size)) {
                            ++count;
                        }
                    }
                    
                }
            }
        }
    }

    std::cout << "Part 2 Solution: " << count << std::endl;
}

void solve_part1(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    std::vector<std::string> grid; 
    while (getline(input_file, line))
        grid.push_back(line);
    
    int count = 0;
    for (int line = 0; line < grid.size(); ++line) {
        for (int c = 0; c < grid[line].length(); ++c) {
            if (grid[line][c] == '#') {
                for (int diff = 1; c + diff < grid[line].length(); ++diff) {
                    std::pair<int, int> square_size = { diff, 0 };
                    if (check_square(grid, line, c, square_size))
                        ++count;
                }
            }
        }
    }

    std::cout << "Part 1 Solution: " << count << std::endl;
}

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string path(argv[i]);
        std::cout << "--- " << path << " ---\n";
        solve_part1(path);
        solve_part2(path);
    }
}
