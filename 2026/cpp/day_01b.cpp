#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main(int argc, char** argv) {

    std::string input = "../input/day_01_input";
    if (argc > 1) {
      input = argv[1];
    }
  
    std::string line;
    std::fstream file(input);
    std::unordered_map<int, int> ids_to_count;
    while(std::getline(file, line)) {
        ids_to_count[stoi(line)]++;
    }
    std::vector<std::array<int,2>> ids_with_count;
    for (const auto& [id, count] : ids_to_count) {
        ids_with_count.push_back({{id, count}});
    }
    std::partial_sort(ids_with_count.begin(), ids_with_count.begin() + 3, ids_with_count.end(), [](const auto& e1, const auto& e2) {return e1[1] < e2[1];});
    std::cout << ids_with_count[0][0] * ids_with_count[1][0] * ids_with_count[2][0] << '\n';
    return 0;
}
