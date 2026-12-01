#include <common/read.h>

#include <iostream>
#include <istream>
#include <string>
#include <utility>
#include <vector>

namespace aoc {

std::vector<std::string> read_all_input_lines(std::istream& stream) {
    std::string buffer {};
    std::vector<std::string> result {};
    while (std::getline(stream, buffer)) {
        result.emplace_back(std::move(buffer));
    }

    return result;
}

} // namespace aoc
