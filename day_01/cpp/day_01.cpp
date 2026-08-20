#include <cassert>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

std::vector<int> parse_input(const std::string &input) {
    std::vector<int> dirs;
    std::istringstream stream(input);
    std::string line;

    while (std::getline(stream, line)) {
        while (!line.empty() && std::isspace(static_cast<unsigned char>(line.back()))) {
            line.pop_back();
        }

        if (line.empty()) {
            continue;
        }

        const char dir = line[0];
        const int amount = std::stoi(line.substr(1));

        switch (dir) {
        case 'L':
            dirs.push_back(-amount);
            break;
        case 'R':
            dirs.push_back(amount);
            break;
        default:
            throw std::runtime_error("unexpected dir");
        }
    }

    return dirs;
}

std::pair<int, int> day_1(const std::string &input) {
    const std::vector<int> dirs = parse_input(input);

    int zero_count = 0;
    int zero_click_count = 0;
    int current = 50;

    for (const int dir : dirs) {
        for (int step = 0; step < std::abs(dir); step++) {
            if (dir < 0) {
                current -= 1;
            } else {
                current += 1;
            }

            if (current == 100) {
                current = 0;
            }

            if (current == -1) {
                current = 99;
            }

            if (current == 0) {
                zero_click_count += 1;
            }
        }

        if (current == 0) {
            zero_count += 1;
        }
    }

    return {zero_count, zero_click_count};
}

std::string read_file(const std::string &path) {
    std::ifstream file(path);

    if (!file) {
        throw std::runtime_error("failed to open " + path);
    }

    std::ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

} // namespace

int main() {
    const std::string test_input = read_file("../test_input.txt");
    const std::string input = read_file("../input.txt");

    const auto [test_part_1, test_part_2] = day_1(test_input);
    assert(test_part_1 == 3);
    assert(test_part_2 == 6);

    assert(day_1("R60").second == 1);
    assert(day_1("L60").second == 1);

    const auto [part_1, part_2] = day_1(input);
    std::cout << "[part_1] = " << part_1 << '\n';
    std::cout << "[part_2] = " << part_2 << '\n';

    return 0;
}
