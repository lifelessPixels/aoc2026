#include <algorithm>
#include <format>
#include <iostream>

#include <common/read.h>
#include <common/types.h>

int main() {
    // read the map
    auto map = aoc::read_all_input_lines();
    usz width = map.begin()->size();
    usz height = map.size();
    std::cout << std::format("map size: {} x {}\n", width, height);

    // helper functions
    auto square_exists = [&](usz x, usz y) { return x < width && y < height; };
    auto is_square_tree = [&](usz x, usz y) { return map[y][x] == '#'; };

    // NOTE: this is BAD
    // iterate over the map
    usz result = 0;
    for (usz x = 0; x < width; x++) {
        for (usz y = 0; y < height; y++) {
            // if not a tree, ignore it
            if (!is_square_tree(x, y))
                continue;

            // iterate over possible squares
            auto max_size = std::min(width - x, height - y);
            for (usz epsilon = 1; epsilon < max_size; epsilon++) {
                // check the possible corner coordinates
                if (!is_square_tree(x + epsilon, y) || !is_square_tree(x, y + epsilon) || !is_square_tree(x + epsilon, y + epsilon))
                    continue;

                // if all are trees, increment result
                result++;
            }
        }
    }

    // print result
    std::cout << std::format("result: {}\n", result);
}
