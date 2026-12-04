#include <format>
#include <iostream>

#include <common/read.h>
#include <common/types.h>

usz calculate_no_rotation(const std::vector<std::string>& map, isz width, isz height) {
    // helper functions
    auto is_square_tree = [&](isz x, isz y) { return map[y][x] == '#'; };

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

    return result;
}

usz calculate_rotation(const std::vector<std::string>& map, isz width, isz height) {
    // helper functions
    auto square_exists = [&](isz x, isz y) { return x < width && y < height && x >= 0 && y >= 0; };
    auto is_square_tree = [&](isz x, isz y) { return square_exists(x, y) && map[y][x] == '#'; };

    // iterate over the map
    usz result = 0;
    for (isz x = 0; x < width; x++) {
        for (isz y = 0; y < height; y++) {
            // if not a tree, ignore it
            if (!is_square_tree(x, y))
                continue;

            // iterate over possible squares
            for (isz epsilon_x = 1; epsilon_x < width; epsilon_x++) {
                for (isz epsilon_y = 0; epsilon_y < height; epsilon_y++) {
                    // calculate all the points of the square
                    isz x1 = x + epsilon_x;
                    isz y1 = y + epsilon_y;
                    isz x2 = x1 - epsilon_y;
                    isz y2 = y1 + epsilon_x;
                    isz x3 = x - epsilon_y;
                    isz y3 = y + epsilon_x;

                    // check the possible corner coordinates
                    if (!is_square_tree(x1, y1) || !is_square_tree(x2, y2) || !is_square_tree(x3, y3))
                        continue;

                    // if all are trees, increment result
                    result++;
                }
            }
        }
    }

    return result;
}

int main() {
    // read data
    auto map = aoc::read_all_input_lines();
    usz width = map.begin()->size();
    usz height = map.size();
    std::cout << std::format("map size: {} x {}\n", width, height);

    // run algorithm
    std::cout << std::format("no rotations score: {}\n", calculate_no_rotation(map, width, height));
    std::cout << std::format("rotations score   : {}\n", calculate_rotation(map, width, height));
}
