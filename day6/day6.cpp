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

void solve_part2(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    while (getline(input_file, line)) {

    }
   
    int result = 0;
    std::cout << "Part 2 Solution: " << result << std::endl;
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
