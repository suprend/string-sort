#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#define STRING_SORT_SUBMISSION_NO_MAIN
#include "../submissions/A1m.cpp"
#include "../submissions/A1q.cpp"
#include "../submissions/A1r.cpp"
#include "../submissions/A1rq.cpp"

using namespace std;

namespace {

const string ALPHABET =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "!@#%:;^&*()-.";

vector<string> randomStrings(int size, mt19937& rng) {
    uniform_int_distribution<int> lengthDist(1, 60);
    int alphabetSize = ALPHABET.size();
    uniform_int_distribution<int> charDist(0, alphabetSize - 1);

    vector<string> result;
    result.reserve(size);
    for (int i = 0; i < size; ++i) {
        int length = lengthDist(rng);
        string value;
        value.reserve(length);
        for (int j = 0; j < length; ++j) {
            value.push_back(ALPHABET[charDist(rng)]);
        }
        result.push_back(value);
    }
    return result;
}

void checkSorter(const string& name,
                 const vector<string>& input,
                 void (*sorter)(vector<string>&)) {
    vector<string> expected = input;
    sort(expected.begin(), expected.end());

    vector<string> actual = input;
    sorter(actual);

    if (actual != expected) {
        cerr << "Failed sorter: " << name << ", size=" << input.size() << '\n';
        exit(1);
    }
}

void checkAll(const vector<string>& input) {
    checkSorter("A1m", input, a1m::sortStrings);
    checkSorter("A1q", input, a1q::sortStrings);
    checkSorter("A1r", input, a1r::sortStrings);
    checkSorter("A1rq", input, a1rq::sortStrings);
}

}  // namespace

int main() {
    vector<vector<string>> tests = {
        {},
        {"one"},
        {"ac", "ab", "aa", "ae", "ad"},
        {"abcde", "abcfg", "abc", "abcd", ""},
        {"same", "same", "same"},
        {"prefix_aaaaaZZZZ", "prefix_aaaaaXXXX", "prefix_aaaaaYYYY"}
    };

    mt19937 rng(20260516);
    for (int size : {2, 3, 10, 73, 74, 75, 100, 300, 1000}) {
        vector<string> values = randomStrings(size, rng);
        tests.push_back(values);

        vector<string> sorted = values;
        sort(sorted.begin(), sorted.end());
        tests.push_back(sorted);

        reverse(sorted.begin(), sorted.end());
        tests.push_back(sorted);

        vector<string> prefixed;
        prefixed.reserve(size);
        for (string value : values) {
            prefixed.push_back("prefix_aaaaa" + value);
        }
        tests.push_back(prefixed);
    }

    for (const vector<string>& test : tests) {
        checkAll(test);
    }

    cout << "All reusable submission tests passed\n";
    return 0;
}
