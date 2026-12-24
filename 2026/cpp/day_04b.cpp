#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {

    std::string input = "../input/day_04_input";
    if (argc > 1) {
      input = argv[1];
    }
  
    std::string part_of_line, line;
    std::fstream file(input);
    int sum = 0;
    
    while(std::getline(file, part_of_line)) {
        line += part_of_line;
    }
    for (int i = 1; i <= line.size(); i++) {
        const std::string pattern = line.substr(0, i);
        std::string updated_pattern = pattern;
        bool valid = true;
        for (int pattern_idx = 0, j = 0; j < line.size(); j++, pattern_idx++) {
            pattern_idx = pattern_idx % pattern.size();
            if (updated_pattern[pattern_idx] != '?' && line[j] != '?' && updated_pattern[pattern_idx] != line[j]) {
                valid = false;
                break;
            }
            else if (updated_pattern[pattern_idx] != '?' && line[j] != '?' && updated_pattern[pattern_idx] == line[j]) {
                //this is fine
            }
            else if (updated_pattern[pattern_idx] == '?' && line[j] != '?') {
                updated_pattern[pattern_idx] = line[j];
            }
            else if (updated_pattern[pattern_idx] != '?' && line[j] == '?') {
                // this is fine
            }
            else if (updated_pattern[pattern_idx] == '?' && line[j] == '?') {
                // this is fine
            } else {
                std::cout << "This should not occur" << '\n';
            }
        }
        if (valid) {
            std::cout << i << '\n';
            break;
        }
    }
    return 0;
}
