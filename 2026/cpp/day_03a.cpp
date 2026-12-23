#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <map>
#include <vector>

int find_squares(const std::vector<std::string>& map) {
    const auto n = map.size();
    int count = 0;
    for (int row = 0; row < n - 1; row++) {
        for (int col = 0; col < n - 1; col++) {
            if (map[row][col] == '#') {
                for (int delta = 1; delta < n - col; delta++) {
                    if (row+delta >= n || col+delta >=n) {
                        // std::cout << row << ' ' << col << ' ' << delta << ' ' << n << '\n';
                        break;
                    }
                    if (map[row][col+delta] == '#' && map[row+delta][col] == '#' && map[row+delta][col+delta] == '#') {
                        count++;
                    }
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
