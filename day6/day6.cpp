#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <set>
#include <queue>

typedef struct node {
    int val;
    std::set<int> connections;
} node_t;

std::ostream& operator<<(std::ostream& out, const node_t& node) {
    out << "<" << node.val << ", [";
    for (auto itr = node.connections.begin(); itr != node.connections.end(); ++itr) {
        if (itr != node.connections.begin())
            out << ", ";

        out << *itr;
    }
    out << "]>";
    return out;
}

bool operator==(const node_t& node_a, const node_t& node_b) {
    return node_a.val == node_b.val; 
}

static bool is_center(int start, int side_length, std::vector<node_t>& nodes, std::vector<node_t>& corners) {
    std::pair<int, int> start_check = { start, 0 };
    std::queue<std::pair<int, int>> checks;
    checks.push(start_check);

    std::vector<bool> seen;
    std::vector<bool> seen_at_max;
    seen.resize(nodes.size());
    seen_at_max.resize(nodes.size());
    
    while (!checks.empty()) {
        std::pair<int, int> node_pair = checks.front();
        checks.pop();

        if (seen[node_pair.first])
            continue;

        seen[node_pair.first] = true;
        if (node_pair.second == (side_length - 1))
            seen_at_max[node_pair.first] = true;
        
        node_t node = nodes[node_pair.first];
        
        // corners must be side_length - 1 connections from the center
        if (node_pair.second > (side_length - 1))
            continue;
        
        for (int connection : node.connections) {
            std::pair<int, int> next_check = { connection, node_pair.second + 1 };
            checks.push(next_check);
        }
    }
    
    bool is_corner = true;
    for (node_t corner : corners) {
        if (!seen_at_max[corner.val]) {
            is_corner = false;
            break;
        }
    }

    return is_corner;
}

static void print_map(std::vector<std::vector<int>> map) {
    for (auto y_itr = map.begin(); y_itr != map.end(); ++y_itr) {
        for (auto x_itr = y_itr->begin(); x_itr != y_itr->end(); ++x_itr) {
            if (x_itr != y_itr->begin())
                std::cout << "--";
            std::cout << *x_itr;
        }
    
        std::cout << std::endl;
    }
}

static size_t get_unplaced_connections(node_t& node, std::vector<bool>& placed) {
    size_t unplaced_connections = 0;
    for (int connection : node.connections) {
        if (!placed[connection])
            ++unplaced_connections;
    }

    return unplaced_connections;
}

static bool is_correct_corner(std::vector<std::vector<int>>& map, std::vector<node_t>& nodes, int node, int start) {
    int left = map[start][start - 1];
    int up = map[start - 1][start];

    node_t left_node = nodes[left];
    node_t up_node = nodes[up];
    
    bool found_left = false;
    for (int connection : left_node.connections) {
        if (connection == node) {
            found_left = true;
            break;
        }
    }

    bool found_up = false;
    for (int connection : up_node.connections) {
        if (connection == node) {
            found_up = true;
            break;
        }
    }

    return found_left && found_up;
}

static std::vector<bool> fill_in_square(std::vector<std::vector<int>>& map, std::vector<node_t>& nodes, std::vector<bool>& placed, int start) {
    int first = -1;
    bool is_center = false;
    for (node_t node : nodes) {
        if (placed[node.val])
            continue;

        size_t unplaced_connections = get_unplaced_connections(node, placed);
        if (start == 0 && unplaced_connections == 2) {
            first = node.val;
            break;
        } else if (unplaced_connections == 2 && is_correct_corner(map, nodes, node.val, start)) {
            first = node.val;
            break;
        } if (unplaced_connections == 0) {
            first = node.val;
            is_center = true;
            break;
        }
    }
    
    std::vector<bool> just_placed;
    just_placed.resize(nodes.size());

    map[start][start] = first;
    just_placed[first] = true;
    if (is_center)
        return just_placed;

    std::pair<int, int> diffs[4] = {
        { 1, 0 },
        { 0, 1 },
        { -1, 0 },
        { 0, -1 },
    };
    int diff_idx = 0;
    std::pair<int, int> diff = diffs[diff_idx];
    std::pair<int, int> coords = { start, start };
    
    node_t current = nodes[first];
    do {
        for (int connection : current.connections) {
            // some nodes aren't guaranteed to appear in the graph so skip these 
            if (current.connections.size() == 0) {
                placed[current.val] = true;
                break;
            }

            if (placed[connection] || just_placed[connection])
                continue;

            node_t node = nodes[connection];
            size_t unplaced_connections = get_unplaced_connections(node, placed);
            if (unplaced_connections == 2) {
                ++diff_idx;
                map[coords.second + diff.second][coords.first + diff.first] = connection;
                just_placed[connection] = true;
                current = nodes[connection];
                break;
            } else if (unplaced_connections == 3) {
                map[coords.second + diff.second][coords.first + diff.first] = connection;
                just_placed[connection] = true;
                current = nodes[connection];
                break;
            }
        }

        coords.first += diff.first;
        coords.second += diff.second;

        diff = diffs[diff_idx];
    } while (coords.first != start || coords.second != start);

    return just_placed;
}

static std::vector<std::vector<int>> create_map(std::vector<node_t>& nodes) {
    std::vector<node_t> corners;
    int num_edges = 0;
    for (node_t node : nodes) {
        // count walls to get side length 
        if (node.connections.size() == 3)
            ++num_edges;

        // save all corners 
        if (node.connections.size() == 2)
            corners.push_back(node);
    }

    int side_length = (num_edges / 4) + 2;

    std::vector<std::vector<int>> map;
    map.resize(side_length);
    for (std::vector<int>& row : map)
        row.resize(side_length);
    
    std::vector<bool> placed;
    placed.resize(nodes.size());
    for (node_t node : nodes) {
        if (node.connections.size() == 0)
            placed[node.val] = true;
    }
    
    for (int i = 0; i < (side_length + 1) / 2; ++i) {
        std::vector<bool> just_placed = fill_in_square(map, nodes, placed, i);
        for (int j = 0; j < just_placed.size(); ++j) {
            if (just_placed[j])
                placed[j] = true;
        }
    }
    
    return map;
}

static inline int calculate_distance(std::pair<int, int> coord1, std::pair<int, int> coord2) {
    return (coord1.first - coord2.first) * (coord1.first - coord2.first) + (coord1.second - coord2.second) * (coord1.second - coord2.second);
}

static std::vector<std::pair<int, int>> get_coordinates(std::vector<std::vector<int>>& map) {
    std::vector<std::pair<int, int>> coords;
    coords.resize(4);
    int x = 0;
    int y = 0;
    for (auto y_itr = map.begin(); y_itr != map.end(); ++y_itr) {
        for (auto x_itr = y_itr->begin(); x_itr != y_itr->end(); ++x_itr) {
            if (*x_itr == 1 || *x_itr == 2 || *x_itr == 3) {
                std::pair<int, int> coord = { x, y };
                coords[(*x_itr) - 1] = coord;
            } else if (*x_itr == 2026) {
                std::pair<int, int> coord = { x, y };
                coords[3] = coord;
            }
            ++x;
        }
        x = 0;
        ++y;
    }

    return coords;
}

void solve_part2(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    std::vector<node_t> nodes;
    while(getline(input_file, line)) {
        std::stringstream line_stream(line);
        std::string val_str;
        std::string connection_str;
        
        getline(line_stream, val_str, '-');
        int val = stoi(val_str);
        if (val >= nodes.size())
            nodes.resize(val + 1);

        nodes[val].val = val;
        
        while (getline(line_stream, connection_str, ',')) {
            int connection = stoi(connection_str);
            
            nodes[val].connections.insert(connection);

            if (connection >= nodes.size())
                nodes.resize(connection + 1);
            nodes[connection].connections.insert(val);
            nodes[connection].val = connection;
        }
    }

    std::vector<std::vector<int>> map = create_map(nodes);
    
    /*
     * I didn't want to write a gaussian elimination algorithm so I just calculated the equations for you then you can just 
     * plot them, find the intersection and that will be the result
     */

    std::vector<std::pair<int, int>> coords = get_coordinates(map);

    int dist_1 = calculate_distance(coords[0], coords[3]);
    int dist_2 = calculate_distance(coords[1], coords[3]);
    int dist_3 = calculate_distance(coords[2], coords[3]);

    std::cout << "Part 2 Solution: Plot and find intersection: " << std::endl;
    std::cout << "(47-x)^2 + (30-y)^2 = " << dist_1 << std::endl;
    std::cout << "(29-x)^2 + (59-y)^2 = " << dist_2 << std::endl;
    std::cout << "(56-x)^2 + (35-y)^2 = " << dist_3 << std::endl;
}

void solve_part1(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    std::vector<node_t> nodes;
    while(getline(input_file, line)) {
        std::stringstream line_stream(line);
        std::string val_str;
        std::string connection_str;
        
        getline(line_stream, val_str, '-');
        int val = stoi(val_str);
        if (val >= nodes.size())
            nodes.resize(val + 1);

        nodes[val].val = val;
        
        while (getline(line_stream, connection_str, ',')) {
            int connection = stoi(connection_str);
            
            nodes[val].connections.insert(connection);

            if (connection >= nodes.size())
                nodes.resize(connection + 1);
            nodes[connection].connections.insert(val);
            nodes[connection].val = connection;
        }
    }
    
    std::vector<node_t> edges; 
    std::vector<node_t> corners;
    for (node_t node : nodes) {
        // count walls to get side length 
        if (node.connections.size() == 3)
            edges.push_back(node);

        // save all corners 
        if (node.connections.size() == 2)
            corners.push_back(node);
    }

    int side_length = (edges.size() / 4) + 2;

    int num_checked = 0;
    int result = 0; 
    std::vector<int> narrowed_search_space;
    for (node_t node : nodes) {
        ++num_checked;
        bool is_corner = false;
        for (node_t corner : corners) {
            if (node == corner) {
                is_corner = true;
                break;
            }
        }
        
        // skip corner's because they are the same distance from other corners
        if (is_corner)
            continue;
        
        // narrow search space to those that are side_length - 1 nodes away from a corner
        if (is_center(node.val, side_length, nodes, corners)) {
            result = node.val;
            break;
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
