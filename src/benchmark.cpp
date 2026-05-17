#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "../include/string_sort_lab.hpp"

using namespace std;
using namespace string_sort_lab;

namespace {

struct Dataset {
    string name;
    vector<string> values;
};

vector<Dataset> makeDatasets(StringGenerator& generator, int size) {
    int swapsCount = max(1, size / 20);
    return {
        {"random", generator.generateRandomArray(size)},
        {"reverse_sorted", generator.generateReverseSortedArray(size)},
        {"nearly_sorted", generator.generateNearlySortedArray(size, swapsCount)},
        {"common_prefix", generator.generatePrefixArray(size, "prefix_aaaaa")}
    };
}

}  // namespace

int main(int argc, char** argv) {
    int minSize = 100;
    int maxSize = 3000;
    int step = 100;
    int repeats = 5;
    string outputPath = "data/results.csv";

    if (argc >= 2) {
        repeats = stoi(argv[1]);
    }
    if (argc >= 3) {
        outputPath = argv[2];
    }
    if (argc >= 4) {
        maxSize = stoi(argv[3]);
    }

    ofstream output(outputPath);
    if (!output) {
        cerr << "Cannot open " << outputPath << '\n';
        return 1;
    }

    output << "size,dataset,algorithm,repeat,time_us,char_comparisons\n";

    for (int size = minSize; size <= maxSize; size += step) {
        for (int repeat = 1; repeat <= repeats; ++repeat) {
            StringGenerator generator(123456u + size * 31u + repeat);
            vector<Dataset> datasets = makeDatasets(generator, size);

            for (const Dataset& dataset : datasets) {
                vector<string> expected = dataset.values;
                sort(expected.begin(), expected.end());

                for (Algorithm algorithm : allAlgorithms()) {
                    SortResult result = sortWithStats(dataset.values, algorithm);
                    if (result.values != expected) {
                        cerr << "Sorting failed: size=" << size
                             << ", dataset=" << dataset.name
                             << ", algorithm=" << algorithmName(algorithm)
                             << '\n';
                        return 2;
                    }

                    output << size << ','
                           << dataset.name << ','
                           << algorithmName(algorithm) << ','
                           << repeat << ','
                           << result.stats.timeMicroseconds << ','
                           << result.stats.charComparisons << '\n';
                }
            }
        }
        cerr << "finished size " << size << '\n';
    }

    return 0;
}
