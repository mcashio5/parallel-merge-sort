#include <cstdlib>
#include <iostream>
#include <vector>

#include "mergesort_common.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        print_usage_seq(argv[0]);
        return 1;
    }

    const std::size_t n = static_cast<std::size_t>(std::strtoull(argv[1], nullptr, 10));
    const unsigned int seed = (argc == 3) ? static_cast<unsigned int>(std::strtoul(argv[2], nullptr, 10)) : 12345U;

    if (n == 0) {
        std::cerr << "Array size must be greater than 0\n";
        return 1;
    }

    std::vector<int> arr(n);
    std::vector<int> temp(n);
    generateMergeSortData(arr, seed);

    const auto start = std::chrono::high_resolution_clock::now();
    mergesort_seq_recursive(arr.data(), 0, n - 1, temp.data());
    const auto end = std::chrono::high_resolution_clock::now();

    RunResult result;
    result.seconds = std::chrono::duration<double>(end - start).count();
    result.sorted = checkMergeSortResult(arr);

    print_result_line("seq", n, 1, 0, seed, result);
    if (!result.sorted) {
        return 2;
    }

    return 0;
}
