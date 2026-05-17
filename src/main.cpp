#include <iostream>
#include <string>
#include <vector>

#include "../include/string_sort_lab.hpp"

using namespace std;
using namespace string_sort_lab;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<string> values(n);
    for (string& value : values) {
        cin >> value;
    }

    SortStats stats;
    sortInPlace(values, Algorithm::MsdRadixSortWithQuickSort, stats);

    for (const string& value : values) {
        cout << value << '\n';
    }

    return 0;
}
