#include <algorithm>
#include <array>
#include <format>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>

#include <common/read.h>
#include <common/types.h>

int main() {
    // count occurences in the input stream
    std::unordered_map<usz, usz> counts {};
    auto lines = aoc::read_all_input_lines();
    for (auto& line : lines) {
        auto value = std::stoull(line);
        auto [iterator, just_inserted] = counts.try_emplace(value, 1);
        if (!just_inserted)
            iterator->second++;
    }

    // find the three most common ones
    static constexpr usz max_count = 3;
    std::array<usz, max_count> results {};
    for (usz index = 0; index < max_count; index++) {
        usz max_count_id { 0 };
        usz max_count { 0 };
        for (auto& [key, value] : counts) {
            if (value > max_count) {
                max_count_id = key;
                max_count = value;
            }
        }

        // we can remove the max_count_id from the list now and add it to the results
        counts.erase(max_count_id);
        results[index] = max_count_id;
    }

    // print the result
    auto result = std::ranges::fold_left(results, 1, std::multiplies {});
    std::cout << std::format("result: {}\n", result);
}
