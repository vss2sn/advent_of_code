#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <map>

int main(int argc, char** argv) {

    std::string input = "../input/day_02_input";
    if (argc > 1) {
      input = argv[1];
    }
  
    std::string program;
    std::fstream file(input);
    std::array<char, 6> pattern {'r','o','y','g','b','v'};
    auto rev_pattern = pattern;
    std::reverse(std::begin(rev_pattern)+1, std::end(rev_pattern)); // starting point is always 'r', else might need to append an 'r' at the back
    while(std::getline(file, program)) { // handle multiple programs as in sample input
        program = "r" + program; // starting point is always 'r'
        std::map<int, int> letter_to_count;
        for (const auto c : program) {
            letter_to_count[c]++;
        }
        int dist = 0;
        int i = 0; 
        while(i < rev_pattern.size()) {
            const auto count = letter_to_count[rev_pattern[i]];
            dist += (count-1) * pattern.size();
            int decrement = 0;
            char prev = rev_pattern [i];
            i++;
            while(i < rev_pattern.size() && !letter_to_count.contains(rev_pattern[i])) {
                decrement += 1;
                i++;
            }
            if (i < rev_pattern.size()) {
                dist += pattern.size() - 1 - decrement;
            }
        }
        std::cout << dist << '\n';
    }
    return 0;
}
