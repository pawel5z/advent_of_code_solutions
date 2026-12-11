add_executable(
    2026_day04_part1
    part1.cpp
    # ${CMAKE_SOURCE_DIR}/cpp_utils/utils.cpp
)
set_target_properties(2026_day04_part1 PROPERTIES OUTPUT_NAME "solve_part_1")

add_executable(
    2026_day04_part2
    part2.cpp
    # ${CMAKE_SOURCE_DIR}/cpp_utils/utils.cpp
)
set_target_properties(2026_day04_part2 PROPERTIES OUTPUT_NAME "solve_part_2")
