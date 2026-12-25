#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

// For sample input
// const std::array<int, 2> coords_of_1_in_puzzle_coordinates = {{11,20}};
// const std::array<int, 2> coords_of_2_in_puzzle_coordinates = {{10,22}};
// const std::array<int, 2> coords_of_3_in_puzzle_coordinates = {{12,20}};

// For main input
const std::array<int, 2> coords_of_1_in_puzzle_coordinates = {{47, 30}};
const std::array<int, 2> coords_of_2_in_puzzle_coordinates = {{29, 59}};
const std::array<int, 2> coords_of_3_in_puzzle_coordinates = {{56, 35}};

void print_grid(const std::vector<std::vector<int>>& grid) {
    for (const auto& row : grid) {
        for(const auto ele : row) {
            std::cout << ele << ' '; 
        }
        std::cout << '\n';
    }
}

void flip_about_center_vertical_line(std::vector<std::vector<int>>& grid) {
    const auto n_cols = grid[0].size();
    for (auto& row : grid) {
        for (int col_idx = 0; col_idx < n_cols/2; col_idx++) {
            std::swap(row[col_idx], row[n_cols - col_idx - 1]);    
        }
    }
}

void flip_about_center_horizontal_line(std::vector<std::vector<int>>& grid) {
    const auto n_rows = grid.size();
    for (int row_idx = 0; row_idx < n_rows/2; row_idx++) {
        std::swap(grid[row_idx], grid[n_rows - row_idx - 1]);
    }
}

void flip_about_diagonal_line(std::vector<std::vector<int>>& grid) {
    const auto n_rows = grid.size();
    const auto n_cols = grid[0].size();
    for (int row_idx = 0; row_idx < n_rows; row_idx++) {
        for (int col_idx = row_idx + 1; col_idx < n_cols; col_idx++) {
            std::swap(grid[row_idx][col_idx], grid[col_idx][row_idx]);
        }
    }
}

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
    return grid;
}

std::pair<int, std::vector<int>> parse_line(const std::string& line) {
    const auto dash_idx = line.find('-');
    const int from = std::stoi(line.substr(0, dash_idx));
    std::vector<int> tos;
    auto comma_idx = dash_idx;
    auto next_comma_idx = line.find(',', comma_idx+1);
    while (next_comma_idx != std::string::npos) {
        tos.push_back(std::stoi(line.substr(comma_idx + 1, next_comma_idx - comma_idx - 1)));
        comma_idx = next_comma_idx;
        next_comma_idx = line.find(',', comma_idx + 1);
    }
    tos.push_back(std::stoi(line.substr(comma_idx + 1, line.size() - comma_idx - 1)));
    return {from, tos};
}

std::pair<bool, std::array<int, 2>> find_element(const std::vector<std::vector<int>>& grid, const int id) {
    for (int row_idx = 0; row_idx < grid.size(); row_idx++) {
        for (int col_idx = 0; col_idx < grid[0].size(); col_idx++) {
            if (grid[row_idx][col_idx] == id) {
                return {true, {{row_idx, col_idx}}};
            }
        }
    }
    return {false, {{-1,-1}}};
}

bool check_if_aligned(const std::vector<std::vector<int>>& grid) {
    const auto [found_1, coords_of_1] = find_element(grid, 1);
    const std::array<int, 2> delta = {{coords_of_1[0] - coords_of_1_in_puzzle_coordinates[0], coords_of_1[1] - coords_of_1_in_puzzle_coordinates[1]}};
    const int n_rows = grid.size();
    const int n_cols = grid[0].size();
    if (coords_of_2_in_puzzle_coordinates[0] + delta[0] < 0 || coords_of_2_in_puzzle_coordinates[1] + delta[1] < 0 ||coords_of_2_in_puzzle_coordinates[0] + delta[0] > n_rows || coords_of_2_in_puzzle_coordinates[1] + delta[1] > n_cols) {
        return false;
    }
    if (coords_of_3_in_puzzle_coordinates[0] + delta[0] < 0 || coords_of_3_in_puzzle_coordinates[1] + delta[1] < 0 ||coords_of_3_in_puzzle_coordinates[0] + delta[0] > n_rows || coords_of_3_in_puzzle_coordinates[1] + delta[1] > n_cols) {
        return false;
    }
    if (grid[coords_of_2_in_puzzle_coordinates[0] + delta[0]][coords_of_2_in_puzzle_coordinates[1] + delta[1]] == 2 && 
            grid[coords_of_3_in_puzzle_coordinates[0] + delta[0]][coords_of_3_in_puzzle_coordinates[1] + delta[1]] == 3) {
        const auto [found_7, coords_of_7] = find_element(grid, 7);
        if (found_7) {
            std::cout << (coords_of_7[0] - delta[0]) << ',' << (coords_of_7[1] - delta[1]) << '\n';
        } else {
            std::cout << "7 not found" << '\n';
        }
        const auto [found_2026, coords_of_2026] = find_element(grid, 2026);
        if (found_2026) {
            std::cout << (coords_of_2026[0] - delta[0]) << ',' << (coords_of_2026[1] - delta[1]) << '\n';
        } else {
            std::cout << "2026 not found" << '\n';
        }
        return true;
    }
    return false;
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
    
    auto grid = build_grid(links);
    if(check_if_aligned(grid)) return 0;
    flip_about_center_horizontal_line(grid);
    if(check_if_aligned(grid)) return 0;
    flip_about_center_vertical_line(grid);
    if(check_if_aligned(grid)) return 0;
    flip_about_center_horizontal_line(grid);
    if(check_if_aligned(grid)) return 0;
    flip_about_diagonal_line(grid);
    if(check_if_aligned(grid)) return 0;
    flip_about_center_horizontal_line(grid);
    if(check_if_aligned(grid)) return 0;
    flip_about_center_vertical_line(grid);
    if(check_if_aligned(grid)) return 0;
    flip_about_center_horizontal_line(grid);
    if(check_if_aligned(grid)) return 0;
    
    std::cout << "Not aligned" <<'\n';
    return 0;
}
