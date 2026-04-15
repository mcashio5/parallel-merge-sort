#include <cstdlib>
#include <iostream>
#include <vector>

#include "mergesort_common.hpp"
#include "omp_tasking.hpp"

void mergesort_par_recursive(int* arr, std::size_t l, std::size_t r, int* temp, std::size_t threshold) {
    if (l >= r) {
        return;
    }

    const std::size_t size = r - l + 1;
    if (size <= threshold) {
        mergesort_seq_recursive(arr, l, r, temp);
        return;
    }

    const std::size_t mid = l + (r - l) / 2;

    omptask::taskstart([=]() {
        mergesort_par_recursive(arr, l, mid, temp, threshold);
    });

    omptask::taskstart([=]() {
        mergesort_par_recursive(arr, mid + 1, r, temp, threshold);
    });

    omptask::taskwait();
    merge_ranges(arr, l, mid, r, temp);
}

int main(int argc, char* argv[]) {
    if (argc < 4 || argc > 5) {
        print_usage_par(argv[0]);
        return 1;
    }

    const std::size_t n = static_cast<std::size_t>(std::strtoull(argv[1], nullptr, 10));
    const std::size_t threads = static_cast<std::size_t>(std::strtoull(argv[2], nullptr, 10));
    const std::size_t threshold = static_cast<std::size_t>(std::strtoull(argv[3], nullptr, 10));
    const unsigned int seed = (argc == 5) ? static_cast<unsigned int>(std::strtoul(argv[4], nullptr, 10)) : 12345U;

    if (n == 0 || threads == 0 || threshold == 0) {
        std::cerr << "n, threads, and threshold must all be greater than 0\n";
        return 1;
    }

    std::vector<int> arr(n);
    std::vector<int> temp(n);
    generateMergeSortData(arr, seed);

    const auto start = std::chrono::high_resolution_clock::now();
    omptask::doinparallel(threads, [&]() {
        mergesort_par_recursive(arr.data(), 0, n - 1, temp.data(), threshold);
    });
    const auto end = std::chrono::high_resolution_clock::now();

    RunResult result;
    result.seconds = std::chrono::duration<double>(end - start).count();
    result.sorted = checkMergeSortResult(arr);

    print_result_line("par", n, threads, threshold, seed, result);
    if (!result.sorted) {
        return 2;
    }

    return 0;
}
