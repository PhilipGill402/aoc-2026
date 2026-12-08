#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <queue>
#include <ctype.h>

typedef enum token_type {
    TOK_APPEND,
    TOK_MULT,
    TOK_DIV,
    TOK_REPLACE,
    TOK_OCT,
    TOK_BKSP,
    TOK_INVALID
} token_type_e;

typedef struct token {
    token_type_e type;
    int x;
    int y;
} token_t;

static std::vector<token_t> parse_input(std::vector<std::string>& strings) {
    std::vector<token_t> tokens;
    for (std::string tok : strings) {
        std::string data = tok.substr(1, tok.length() - 2);
        
        token_t token = { 
            .type = TOK_INVALID,
            .x = 0,
            .y = 0,
        };

        if (data == "bksp") {
            token = (token_t) {
                .type = TOK_BKSP,
            };
        } else if (data == "oct") {
            token = (token_t) {
                .type = TOK_OCT,
            };
        } else if (data[0] == '*') {
            token = (token_t) {
                .type = TOK_MULT,
                .x = data[1] - '0',
            };
        } else if (data[0] == '/') {
            token = (token_t) {
                .type = TOK_DIV,
                .x = data[1] - '0',
            };
        } else if (isdigit(data[0]) && data.length() == 1) {
            token = (token_t) {
                .type = TOK_APPEND,
                .x = data[0] - '0',
            };
        } else if (isdigit(data[0]) && data.length() == 4) {
            token = (token_t) {
                .type = TOK_REPLACE,
                .x = data[0] - '0',
                .y = data[3] - '0',
            };
        }

        tokens.push_back(token);
    }

    return tokens;
}

static int solve_permutation(std::vector<token_t> toks, bool is_part2) {
    std::string val = "0";
    for (token_t tok : toks) {
        switch (tok.type) {
            case TOK_APPEND: {
                std::string x = std::to_string(tok.x);
                if (is_part2 && (val + x).length() > 4)
                    break;

                val += x;
            } break;

            case TOK_MULT: {
                int val_int = stoi(val);
                val_int *= tok.x;
                if (is_part2 && std::to_string(val_int).length() > 4)
                    break;

                val = std::to_string(val_int);
            } break;

            case TOK_DIV: {
                int val_int = stoi(val);
                val_int /= tok.x;
                if (is_part2 && std::to_string(val_int).length() > 4)
                    break;

                val = std::to_string(val_int);
            } break;

            case TOK_REPLACE: {
                for (size_t i = 0; i < val.length(); ++i) {
                    if (val[i] == (tok.x + '0'))
                        val[i] = (tok.y + '0');
                }
            } break;

            case TOK_OCT: {
                int val_int = stoi(val);
                std::ostringstream oss;
                oss << std::oct << val_int;
                if (is_part2 && oss.str().length() > 4)
                    break;

                val = oss.str();
            } break;
            case TOK_BKSP: {
                if (val.length() == 1)
                    val = "0";
                else
                    val = val.substr(0, val.length() - 1); 
            } break;

            default: {
                std::cout << "SHOULD NEVER HAPPEN";
                exit(1);
            } break;
        }
    }

    return stoi(val);
}

void solve_part2(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    getline(input_file, line);
    
    // algorithm:
    // 1. add all single tokens to queue
    // 2. repeat until length of permutation > 3
    //  3. pop token
    //  4. add result to set
    //  5. add append all other tokens to vec and add each new vec to queue

    std::vector<std::string> strings;
    std::string str;
    std::stringstream line_toks(line);
    while (getline(line_toks, str, ' '))
        strings.push_back(str);
   
    std::vector<token_t> tokens = parse_input(strings);
    std::set<int> results;
    std::queue<std::vector<token_t>> perm_queue;
    for (token_t tok : tokens) {
        std::vector<token_t> permutation = { tok };
        perm_queue.push(permutation);
    }
    
    while (!perm_queue.empty()) {
        std::vector<token_t> perm = perm_queue.front();
        perm_queue.pop();

        int new_result = solve_permutation(perm, true);
        
        auto new_result_itr = results.find(new_result);
        if (new_result_itr != results.end())
            continue;

        results.insert(new_result);

        for (token_t tok : tokens) {
            std::vector<token_t> new_perm(perm);
            new_perm.push_back(tok);
            perm_queue.push(new_perm);
        }
    }


    int result = 0;
    for (int x : results)
        result += x;

    std::cout << "Part 2 Solution: " << result << std::endl;
}

void solve_part1(std::string path) {
    std::ifstream input_file(path);
    std::string line;
    getline(input_file, line);
    
    // algorithm:
    // 1. add all single tokens to queue
    // 2. repeat until length of permutation > 3
    //  3. pop token
    //  4. add result to set
    //  5. add append all other tokens to vec and add each new vec to queue

    std::vector<std::string> strings;
    std::string str;
    std::stringstream line_toks(line);
    while (getline(line_toks, str, ' '))
        strings.push_back(str);
   
    std::vector<token_t> tokens = parse_input(strings);
    std::set<int> results;
    std::queue<std::vector<token_t>> perm_queue;
    for (token_t tok : tokens) {
        std::vector<token_t> permutation = { tok };
        perm_queue.push(permutation);
    }

    while (!perm_queue.empty() && perm_queue.front().size() != 4) {
        std::vector<token_t> perm = perm_queue.front();
        perm_queue.pop();

        int new_result = solve_permutation(perm, false);
        results.insert(new_result);

        for (token_t tok : tokens) {
            std::vector<token_t> new_perm(perm);
            new_perm.push_back(tok);
            perm_queue.push(new_perm);
        }
    }


    int result = 0;
    for (int x : results)
        result += x;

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
