#include <algorithm>
#include <cstdint>
#include <iostream>
#include <print>
#include <ranges>
#include <unordered_map>

std::unordered_map<uint64_t, uint64_t> id_counts;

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

  uint64_t product = 1;

  for (const auto& i : std::views::iota(0, 3)) {
    auto max_count_id = std::max_element(
        id_counts.begin(), id_counts.end(), [](const auto& a, const auto& b) {
          return a.second < b.second;
        });
    product *= max_count_id->first;
    std::println("id {} count {}", max_count_id->first, max_count_id->second);
    id_counts.erase(max_count_id);
  }

  std::println("{}", product);
}
