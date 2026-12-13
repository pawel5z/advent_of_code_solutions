cmake_minimum_required(VERSION 4.0.0)
set(CMAKE_CXX_STANDARD 26)
project(aoc)

include_directories(
    cpp_utils
)

function(add_solution year day part)
    set(target_name "${year}_day${day}_part${part}")

    set(options "")
    set(oneValueArgs "")
    set(multiValueArgs ADDITIONAL_SOURCES)
    cmake_parse_arguments(PARSE_ARGV 3 arg "${options}" "${oneValueArgs}" "${multiValueArgs}")

    add_executable(
        "${target_name}"
        "part${part}.cpp"
        "${arg_ADDITIONAL_SOURCES}"
    )
    set_target_properties("${target_name}" PROPERTIES OUTPUT_NAME "solve_part_${part}")
endfunction()

add_subdirectory(
    2026
)
