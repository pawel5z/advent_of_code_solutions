#include <algorithm>
#include <cstdint>
#include <iostream>
#include <print>
#include <ranges>
#include <unordered_map>

std::unordered_map<uint64_t, uint64_t> id_counts;

// This gives output
// id 689 count 1
// id 133 count 1
// id 303 count 2
// This time it's unique compared to part 1?
// The correct answer was 815*751*481.
int main() {
  uint64_t id;

  size_t n = 0;
  while (!std::cin.eof()) {
    std::cin >> id;

    try {
      id_counts.at(id)++;
    } catch (std::out_of_range) {
      id_counts.emplace(id, 1);
    }
    n++;
  }
  std::println("{} lines", n);

  // debug
  // for (const auto& id_count : id_counts) {
  //   std::println("id {} count {}", id_count.first, id_count.second);
  // }
  // std::println();

  size_t total_counts = 0;
  uint64_t last_count = 0, current_count = 0;

  while (total_counts < 3 || last_count == current_count) {
    last_count = current_count;
    auto id_count_max = std::min_element(
        id_counts.begin(), id_counts.end(), [](const auto& a, const auto& b) {
          return a.second < b.second;
        });
    current_count = id_count_max->second;
    std::println("id {} count {}", id_count_max->first, id_count_max->second);
    id_counts.erase(id_count_max);
    total_counts++;
  }
}
