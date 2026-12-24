#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <format>

enum class INSTR_TYPE {
    APPEND, MULTIPLY, DIVIDE, REPLACE, OCT, BKSP, UNKNOWN
};

struct Instruction {
    INSTR_TYPE type;
    int val1;
    int val2;

    Instruction(INSTR_TYPE type, int val1, int val2): type{type}, val1{val1}, val2{val2} {}
};

Instruction parse_instr (const std::string& instr) {
    if (instr[1] == '*') {
        return Instruction(INSTR_TYPE::MULTIPLY, std::stoi(instr.substr(2, instr.size() - 3)), 0);
    }
    if (instr[1] == '/') {
        return Instruction(INSTR_TYPE::DIVIDE, std::stoi(instr.substr(2, instr.size() - 3)), 0);
    }
    if (instr[1] == 'o') {
        return Instruction(INSTR_TYPE::OCT, 0, 0);
    }
    if (instr[1] == 'b') {
        return Instruction(INSTR_TYPE::BKSP, 0, 0);
    }
    if (const auto idx = instr.find('-'); idx != std::string::npos) {
        return Instruction(INSTR_TYPE::REPLACE, std::stoi(instr.substr(1, idx - 1)), std::stoi(instr.substr(idx + 2, instr.size()-1 - idx - 2)));
    }
    if (instr[1] - '0' >= 0 && instr[1] - '0' <= 9) {
        return Instruction(INSTR_TYPE::APPEND, std::stoi(instr.substr(1, instr.size() - 2)), 0);
    }
    std::cout << "Should not happen: " << instr << '\n';
    return Instruction(INSTR_TYPE::UNKNOWN,0,0);
}
    
void traverse(int depth, const int val, std::unordered_map<int, int>& seen, std::unordered_set<int>& values, const std::vector<Instruction>& instructions) {
    // std::cout << std::string(depth, '-') + "> " << val << '\n';
    if (std::to_string(val).size() > 4) return;
    values.insert(val);
    if (seen.contains(val) && seen.at(val) <= depth) {
        // std::cout << "returning" << '\n';
        return;
    }
    seen[val] = depth + 1; // Accunt for the fact that this vcalue is being seen at the current level so stop if the same value ios seen at the next depth level
    for (const auto& instruction : instructions) {
        if (instruction.type == INSTR_TYPE::APPEND) {
            // std::cout << "Current: " << std::string(depth, '-') + "> " << val << '\n';
            // std::cout << "Appending; " << (val * 10 + instruction.val1) << '\n';
            traverse(depth + 1, val * 10 + instruction.val1, seen, values, instructions);
        } else if (instruction.type == INSTR_TYPE::MULTIPLY) {
            // std::cout << "Current: " << std::string(depth, '-') + "> " << val << '\n';
            // std::cout << "Multiplying; " << (val * instruction.val1) << '\n';
            traverse(depth + 1, val * instruction.val1, seen, values, instructions);
        } else if (instruction.type == INSTR_TYPE::DIVIDE) {
            // std::cout << "Current: " << std::string(depth, '-') + "> " << val << '\n';
            // std::cout << "Dividing; " << (val / instruction.val1) << '\n';
            traverse(depth + 1, val / instruction.val1, seen, values, instructions);
        } else if (instruction.type == INSTR_TYPE::OCT) {
            // std::cout << "Current: " << std::string(depth, '-') + "> " << val << '\n';
            const auto oct_val = std::stoi(std::format("{:o}", val));
            traverse(depth + 1, oct_val, seen, values, instructions);
        } else if (instruction.type == INSTR_TYPE::BKSP) {
            // std::cout << "Current: " << std::string(depth, '-') + "> " << val << '\n';
            // std::cout << "bksp; " << (val / 10) << '\n';
            traverse(depth + 1, val/10, seen, values, instructions);
        } else if (instruction.type == INSTR_TYPE::REPLACE) {
            std::string temp = std::to_string(val);
            if (temp.find(instruction.val1 + '0') == std::string::npos) continue;
            for (char& c : temp) {
                if (c == instruction.val1 + '0') {
                    c = instruction.val2 + '0';
                    // std::cout << temp << '\n';
                }
            }        
            // std::cout << "Current: " << std::string(depth, '-') + "> " << val << '\n';
            // std::cout << "replace; " << std::stoi(temp) << '\n';
            // exit(0);
            traverse(depth + 1, std::stoi(temp), seen, values, instructions);
        } 
    }
    seen[val] = depth;
    return;
}

int main(int argc, char** argv) {

    std::string input = "../input/day_05_input";
    if (argc > 1) {
      input = argv[1];
    }
  
    std::string line;
    std::fstream file(input);
    std::getline(file, line);
    const char delimiter = ' ';
    std::size_t start = 0;
    std::size_t end = line.find(delimiter, start);
    std::vector<Instruction> instrs;
    
    while(end != std::string::npos) {
        const auto instr_str = line.substr(start, end - start + 1);
        std::cout << instr_str << '\n';
        instrs.emplace_back(parse_instr(instr_str));
        start = end + 1;
        end = line.find(delimiter, start);
    }
    {
        const auto instr_str = line.substr(start, line.size() - start + 1);
        std::cout << instr_str << '\n';
        instrs.emplace_back(parse_instr(instr_str));
    }

    std::unordered_map<int , int> seen;
    std::unordered_set<int> values;
    traverse(0, 0, seen, values, instrs);
    std::vector<int> sorted_values{std::begin(values), std::end(values)};
    std::sort(std::begin(sorted_values), std::end(sorted_values));
    std::size_t sum = 0;
    for (const auto& val : sorted_values) {
        std::cout << val << '\n';
        sum += val;
    }
    std::cout << sum << '\n';
    return 0;
}
