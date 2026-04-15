#ifndef MERGESORT_COMMON_HPP
#define MERGESORT_COMMON_HPP

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

inline void generateMergeSortData(std::vector<int>& arr, unsigned int seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 1000000000);
    for (std::size_t i = 0; i < arr.size(); ++i) {
        arr[i] = dist(rng);
    }
}

inline bool checkMergeSortResult(const std::vector<int>& arr) {
    for (std::size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

inline void merge_ranges(int* arr, std::size_t l, std::size_t mid, std::size_t r, int* temp) {
    if (l >= r) {
        return;
    }

    for (std::size_t i = l; i <= mid; ++i) {
        temp[i] = arr[i];
    }

    std::size_t i = l;
    std::size_t j = mid + 1;
    std::size_t k = l;

    while (i <= mid && j <= r) {
        if (temp[i] <= arr[j]) {
            arr[k++] = temp[i++];
        } else {
            arr[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        arr[k++] = temp[i++];
    }
}

inline void mergesort_seq_recursive(int* arr, std::size_t l, std::size_t r, int* temp) {
    if (l >= r) {
        return;
    }

    std::size_t mid = l + (r - l) / 2;
    mergesort_seq_recursive(arr, l, mid, temp);
    mergesort_seq_recursive(arr, mid + 1, r, temp);
    merge_ranges(arr, l, mid, r, temp);
}

struct RunResult {
    double seconds;
    bool sorted;
};

inline void print_usage_seq(const std::string& program_name) {
    std::cerr << "Usage: " << program_name << " <n> [seed]\n";
}

inline void print_usage_par(const std::string& program_name) {
    std::cerr << "Usage: " << program_name << " <n> <threads> <threshold> [seed]\n";
}

inline void print_result_line(const std::string& mode,
                              std::size_t n,
                              std::size_t threads,
                              std::size_t threshold,
                              unsigned int seed,
                              const RunResult& result) {
    std::cout << "mode=" << mode
              << ",n=" << n
              << ",threads=" << threads
              << ",threshold=" << threshold
              << ",seed=" << seed
              << ",seconds=" << result.seconds
              << ",sorted=" << (result.sorted ? "true" : "false")
              << '\n';
}

#endif
