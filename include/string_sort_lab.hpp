#ifndef STRING_SORT_LAB_HPP
#define STRING_SORT_LAB_HPP

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

#ifndef STRING_SORT_SUBMISSION_NO_MAIN
#define STRING_SORT_SUBMISSION_NO_MAIN
#define STRING_SORT_LAB_DEFINED_NO_MAIN
#endif

#include "../submissions/A1m.cpp"
#include "../submissions/A1q.cpp"
#include "../submissions/A1r.cpp"
#include "../submissions/A1rq.cpp"

#ifdef STRING_SORT_LAB_DEFINED_NO_MAIN
#undef STRING_SORT_LAB_DEFINED_NO_MAIN
#endif

namespace string_sort_lab {

const std::string kAlphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "!@#%:;^&*()-.";

const int kMinLength = 10;
const int kMaxLength = 200;

struct SortStats {
    long long charComparisons = 0;
    long long timeMicroseconds = 0;
};

struct SortResult {
    std::vector<std::string> values;
    SortStats stats;
};

enum class Algorithm {
    LcpMergeSort,
    TernaryStringQuickSort,
    MsdRadixSort,
    MsdRadixSortWithQuickSort
};

inline std::string algorithmName(Algorithm algorithm) {
    switch (algorithm) {
        case Algorithm::LcpMergeSort:
            return "lcp_mergesort";
        case Algorithm::TernaryStringQuickSort:
            return "ternary_string_quicksort";
        case Algorithm::MsdRadixSort:
            return "msd_radix_sort";
        case Algorithm::MsdRadixSortWithQuickSort:
            return "msd_radix_sort_with_quicksort";
    }
    return "unknown";
}

class StringGenerator {
public:
    explicit StringGenerator(uint32_t seed = 42)
        : rng_(seed),
          lengthDist_(kMinLength, kMaxLength),
          charDist_(0, kAlphabet.size() - 1) {}

    std::string randomString(int minLen = kMinLength, int maxLen = kMaxLength) {
        std::uniform_int_distribution<int> lengthDist(minLen, maxLen);
        int length = lengthDist(rng_);

        std::string result;
        result.reserve(length);
        for (int i = 0; i < length; ++i) {
            result.push_back(kAlphabet[charDist_(rng_)]);
        }
        return result;
    }

    std::vector<std::string> generateRandomArray(int size) {
        std::vector<std::string> values;
        values.reserve(size);
        for (int i = 0; i < size; ++i) {
            values.push_back(randomString());
        }
        return values;
    }

    std::vector<std::string> generateReverseSortedArray(int size) {
        std::vector<std::string> values = generateRandomArray(size);
        std::sort(values.begin(), values.end(), std::greater<std::string>());
        return values;
    }

    std::vector<std::string> generateNearlySortedArray(int size, int swapsCount) {
        std::vector<std::string> values = generateRandomArray(size);
        std::sort(values.begin(), values.end());
        if (size <= 1) {
            return values;
        }

        std::uniform_int_distribution<int> indexDist(0, size - 1);
        for (int i = 0; i < swapsCount; ++i) {
            int first = indexDist(rng_);
            int second = indexDist(rng_);
            std::swap(values[first], values[second]);
        }
        return values;
    }

    std::vector<std::string> generatePrefixArray(int size,
                                                 const std::string& prefix) {
        std::vector<std::string> values;
        values.reserve(size);
        for (int i = 0; i < size; ++i) {
            values.push_back(prefix + randomString(4, 32));
        }
        return values;
    }

private:
    std::mt19937 rng_;
    std::uniform_int_distribution<int> lengthDist_;
    std::uniform_int_distribution<int> charDist_;
};

inline void resetSubmissionStats(Algorithm algorithm) {
    switch (algorithm) {
        case Algorithm::LcpMergeSort:
            a1m::resetStats();
            break;
        case Algorithm::TernaryStringQuickSort:
            a1q::resetStats();
            break;
        case Algorithm::MsdRadixSort:
            a1r::resetStats();
            break;
        case Algorithm::MsdRadixSortWithQuickSort:
            a1rq::resetStats();
            break;
    }
}

inline long long submissionComparisons(Algorithm algorithm) {
    switch (algorithm) {
        case Algorithm::LcpMergeSort:
            return a1m::charComparisons;
        case Algorithm::TernaryStringQuickSort:
            return a1q::charComparisons;
        case Algorithm::MsdRadixSort:
            return a1r::charComparisons;
        case Algorithm::MsdRadixSortWithQuickSort:
            return a1rq::charComparisons;
    }
    return 0;
}

inline void sortByAlgorithm(std::vector<std::string>& values, Algorithm algorithm) {
    switch (algorithm) {
        case Algorithm::LcpMergeSort:
            a1m::sortStrings(values);
            break;
        case Algorithm::TernaryStringQuickSort:
            a1q::sortStrings(values);
            break;
        case Algorithm::MsdRadixSort:
            a1r::sortStrings(values);
            break;
        case Algorithm::MsdRadixSortWithQuickSort:
            a1rq::sortStrings(values);
            break;
    }
}

inline void sortInPlace(std::vector<std::string>& values,
                        Algorithm algorithm,
                        SortStats& stats) {
    stats = SortStats{};
    resetSubmissionStats(algorithm);

    auto start = std::chrono::steady_clock::now();
    sortByAlgorithm(values, algorithm);
    auto finish = std::chrono::steady_clock::now();

    stats.timeMicroseconds =
        std::chrono::duration_cast<std::chrono::microseconds>(finish - start)
            .count();
    stats.charComparisons = submissionComparisons(algorithm);
}

inline SortResult sortWithStats(std::vector<std::string> values,
                                Algorithm algorithm) {
    SortResult result;
    result.values = std::move(values);
    sortInPlace(result.values, algorithm, result.stats);
    return result;
}

inline std::vector<Algorithm> allAlgorithms() {
    return {Algorithm::LcpMergeSort,
            Algorithm::TernaryStringQuickSort,
            Algorithm::MsdRadixSort,
            Algorithm::MsdRadixSortWithQuickSort};
}

}  // namespace string_sort_lab

#endif  // STRING_SORT_LAB_HPP
