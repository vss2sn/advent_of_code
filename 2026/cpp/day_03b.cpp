#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <cmath>

int find_squares(const std::vector<std::string>& map) {
    const auto n = map.size();
    int count = 0;
    for (int row = 0; row < n - 1; row++) {
        for (int col = 0; col < n - 1; col++) {
            if (map[row][col] != '#') continue;
            for (int delta_r = 0; row + delta_r < n; delta_r++) {
                for (int delta_c = 1; col + delta_c < n; delta_c++) {
                    if (map[row + delta_r][col + delta_c] != '#') continue;
                    if (row + delta_c >= n || col - delta_r < 0 || map[row + delta_c][col - delta_r] != '#') continue;
                    if (row + delta_r + delta_c >= n || col + delta_c - delta_r >= n || map[row + delta_r + delta_c][col + delta_c - delta_r] != '#') continue;    
                    if (delta_c == 0 && delta_r == 0) continue;
                    // std::cout << row << ' ' << col << ' ' << delta_r << ' ' << delta_c << '\n';
                    count++;
                }
            }
        }
    }
    return count;
}

int main(int argc, char** argv) {
    std::string input = "../input/day_03_input";
    if (argc > 1) {
        input = argv[1];
    }

    std::string line;
    std::fstream file(input);
    std::vector<std::vector<std::string>> maps;
    std::vector<std::string> map;
    
    while(std::getline(file, line)) {
        if (line.empty()) {
            maps.push_back(map);
            map.clear();
            continue;
        }
        map.push_back(line);
    }
    if (!map.empty()) {
        maps.push_back(map);
        map.clear();
    }
    for (const auto& map : maps) {
        // for (const auto& row : map) {
        //     std::cout << row << '\n';
        // }
        std::cout << find_squares(map) << '\n';
    }
}
