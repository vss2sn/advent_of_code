## Advent of Code ##

This repository contains solutions to the Advent of Code puzzles.

#### Current Status ####

| Year | C++ | Python | Link to folders | Link to README.md |
|:----:|:----:|:----:|:----:|:----:|
|2026  |1-2 | - | [Link](/2026/) |[Link](/2026/README.md) |
|2025  |1-12 | - | [Link](/2025/) |[Link](/2025/README.md) |
|2024  |1-25 | - | [Link](/2024/) |[Link](/2024/README.md) |
|2023  |1-25 | - | [Link](/2023/) |[Link](/2023/README.md) |
|2022  |1-25 | - | [Link](/2022/) |[Link](/2022/README.md) |
|2021  |1-25 | - | [Link](/2021/) |[Link](/2021/README.md) |
|2020  |1-25 |1-25 | [Link](/2020/) |[Link](/2020/README.md) |
|2019  |1-25 |1-7 | [Link](/2019/) |[Link](/2019/README.md) |
|2018  |1-25 | - | [Link](/2018/) |[Link](/2018/README.md) |
|2017  |1-25 | - | [Link](/2017/) |[Link](/2017/README.md) |
|2016  |1-25 | - | [Link](/2016/) |[Link](/2016/README.md) |
|2015  |1-25 | - | [Link](/2015/) |[Link](/2015/README.md) |

## To run ##

To run any day's/puzzle's solution, use the following command:

```bash
# To compile
# <clang++/g++> <year>/cpp/day_<##><a/b>.cpp -o <output file>
# To run
# ./<output file> <path to input file>
# ./<output file> <year>/<input/sample_input>/day_<##>_<input/sample_input>

# Sample
g++ 2016/cpp/day_01a.cpp -o a.out
./a.out 2016/input/day_01_input
```

Some of the files might need c++20/23 support, so those will need to be compiled as follows:

```bash
g++-13 2024/cpp/day_01a.cpp -std=gnu++2b -o a.out
./a.out 2024/input/day_01_input
```
