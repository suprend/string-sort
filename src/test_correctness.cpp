#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "../include/string_sort_lab.hpp"

using namespace std;
using namespace string_sort_lab;

int main() {
    vector<vector<string>> fixedTests = {
        {},
        {"one"},
        {"b", "a", "c", "a"},
        {"abcde", "abcfg", "abc", "abcd", ""},
        {"prefix_aaaaaZZZZ", "prefix_aaaaaXXXX", "prefix_aaaaaYYYY"}
    };

    StringGenerator generator(777);
    for (int size : {2, 3, 10, 74, 100, 257}) {
        fixedTests.push_back(generator.generateRandomArray(size));
        fixedTests.push_back(generator.generateReverseSortedArray(size));
        fixedTests.push_back(generator.generateNearlySortedArray(size, max(1, size / 10)));
        fixedTests.push_back(generator.generatePrefixArray(size, "prefix_aaaaa"));
    }

    for (const vector<string>& test : fixedTests) {
        vector<string> expected = test;
        sort(expected.begin(), expected.end());

        for (Algorithm algorithm : allAlgorithms()) {
            SortResult result = sortWithStats(test, algorithm);
            if (result.values != expected) {
                cerr << "Failed algorithm: " << algorithmName(algorithm) << '\n';
                cerr << "Input size: " << test.size() << '\n';
                return 1;
            }
        }
    }

    cout << "All correctness tests passed\n";
    return 0;
}
