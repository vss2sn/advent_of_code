#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

std::vector<std::vector<int>> build_grid (const std::unordered_map<int, std::vector<int>>& links) {
    std::unordered_map<int, std::array<int, 2>> coord_map; // Used only for first row and first coolumn then replaced by grid
    int start = -1;
    for (const auto& [from, tos] : links) {
        if(tos.size() == 2) {
            start = from;
        }
    }
    int n_rows = 0;
    int n_cols = 0;
    coord_map[start] = {{0,0}};
    coord_map[links.at(start)[0]] = {{1,0}};
    coord_map[links.at(start)[1]] = {{0,1}};

    // check which linked node has less than 4 elements and has not been see before
    const auto get_next = [&coord_map, &links](const int node) -> std::pair<bool, int> {
        for (const auto to : links.at(node)) {
            if (links.at(to).size() < 4 && !coord_map.contains(to)) {
                return {true, to}; 
                break;
            }
        }    
        return {false, -1};
    };

    const auto build_outline = [&links, &coord_map, &get_next] (int node_id, const std::array<int, 2>& increment) -> std::array<int, 2> {
        auto [link_exists, next_node_id] = get_next(node_id);
        while(link_exists) {
            auto next_node_coords = coord_map[node_id];
            next_node_coords[0] += increment[0];
            next_node_coords[1] += increment[1];
            coord_map[next_node_id] = next_node_coords;
            if (links.at(next_node_id).size() == 2) { //corner
                return next_node_coords;
            }
            node_id = next_node_id;
            std::tie(link_exists, next_node_id) = get_next(node_id);
        }
        std::cout << "This should not happen" << '\n';
        return {{-1,-1}};
    };
    {
        // Build first row 
        const std::array<int, 2> increment = {{0, 1}};
        const auto last_coords = build_outline(links.at(start)[1], increment);    
        n_cols = last_coords[1]+1;
    }
    {
        // Build first col
        const std::array<int, 2> increment = {{1, 0}};
        const auto last_coords = build_outline(links.at(start)[0], increment);
        n_rows = last_coords[0]+1;
    }
    std::vector<std::vector<int>> grid(n_rows, std::vector<int>(n_cols, 0));
    for (const auto& [id, coords] : coord_map) {
        grid[coords[0]][coords[1]] = id;
    }
    for (int row_idx = 1; row_idx < n_rows; row_idx++) {
        for (int col_idx = 1; col_idx < n_cols; col_idx++) {
            for (const auto& id : links.at(grid[row_idx - 1][col_idx])) {
                if (const auto& ids = links.at(grid[row_idx][col_idx - 1]); 
                        (std::find(std::begin(ids), std::end(ids), id) != ids.end()) && (grid[row_idx-1][col_idx-1] != id)) {
                    grid[row_idx][col_idx] = id;
                    break;
                }
            }
        }
    }
    // for (const auto& row : grid) {
    //     for(const auto ele : row) {
    //         std::cout << ele << ' '; 
    //     }
    //     std::cout << '\n';
    // }
    return grid;
}

std::pair<int, std::vector<int>> parse_line(const std::string& line) {
    // std::cout << line << '\n';
    const auto dash_idx = line.find('-');
    // std::cout << '|' << line.substr(0, dash_idx) << '|' << '\n';
    const int from = std::stoi(line.substr(0, dash_idx));
    std::vector<int> tos;
    auto comma_idx = dash_idx;
    auto next_comma_idx = line.find(',', comma_idx+1);
    while (next_comma_idx != std::string::npos) {
        // std::cout << '|' << line.substr(comma_idx + 1, next_comma_idx - comma_idx - 1) << '|' << '\n';
        tos.push_back(std::stoi(line.substr(comma_idx + 1, next_comma_idx - comma_idx - 1)));
        comma_idx = next_comma_idx;
        next_comma_idx = line.find(',', comma_idx + 1);
    }
    // std::cout << '|' << line.substr(comma_idx + 1, line.size() - comma_idx - 1) << '|' << '\n';
    tos.push_back(std::stoi(line.substr(comma_idx + 1, line.size() - comma_idx - 1)));
    return {from, tos};
}

int main(int argc, char** argv) {

    std::string input = "../input/day_06_input";
    if (argc > 1) {
      input = argv[1];
    }
  
    std::string line;
    std::fstream file(input);

    std::unordered_map<int, std::vector<int>> links;
    while(std::getline(file, line)) {
        const auto [from, tos] = parse_line(line);
        for (const auto& to : tos) {
            links[to].push_back(from);
            links[from].push_back(to);
        }
    }
    
    const auto grid = build_grid(links);
    std::cout << grid[grid.size()/2][grid[0].size()/2] << '\n';
    return 0;
}
