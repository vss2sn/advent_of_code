#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main(int argc, char** argv) {

    std::string input = "../input/day_02_input";
    if (argc > 1) {
      input = argv[1];
    }
  
    std::string program;
    std::fstream file(input);
    constexpr std::array<char, 6> pattern {'r','o','y','g','b','v'};
    constexpr std::array<char, 12> pattern_x2 = {'r','o','y','g','b','v','r','o','y','g','b','v'};
    while(std::getline(file, program)) { // handle multiple programs as in sample input
        int sum = std::distance(std::begin(pattern_x2), std::find(std::begin(pattern_x2), std::end(pattern_x2), program[0]));
        for (int i = 0; i < program.size()-1;i++) {
            const auto it = std::find(std::begin(pattern_x2), std::end(pattern_x2), program[i]);
            const auto it_2 = std::find(std::next(it), std::end(pattern_x2), program[i+1]);
            // std::cout << program[i] << '\n';
            // std::cout << std::distance(it, it_2) << '\n';;
            sum += std::distance(it, it_2);
        }
        std::cout << sum << '\n';
    }
    return 0;
}
