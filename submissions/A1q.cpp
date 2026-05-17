#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace a1q {

long long charComparisons = 0;

void resetStats() {
    charComparisons = 0;
}

int charAt(const string& s, int depth) {
    int length = s.size();
    if (depth >= length) {
        return -1;
    }
    return s[depth];
}

void stringQuickSort(vector<string>& a, int left, int right, int depth) {
    if (left >= right) {
        return;
    }

    int lt = left;
    int gt = right;
    int pivot = charAt(a[left], depth);
    int i = left + 1;

    while (i <= gt) {
        int current = charAt(a[i], depth);
        ++charComparisons;
        if (current < pivot) {
            swap(a[lt++], a[i++]);
        } else {
            ++charComparisons;
            if (current > pivot) {
                swap(a[i], a[gt--]);
            } else {
                ++i;
            }
        }
    }

    stringQuickSort(a, left, lt - 1, depth);
    if (pivot >= 0) {
        stringQuickSort(a, lt, gt, depth + 1);
    }
    stringQuickSort(a, gt + 1, right, depth);
}

void sortStrings(vector<string>& a) {
    int size = a.size();
    if (!a.empty()) {
        stringQuickSort(a, 0, size - 1, 0);
    }
}

}  // namespace a1q

#ifndef STRING_SORT_SUBMISSION_NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> a(n);
    for (string& s : a) {
        cin >> s;
    }

    a1q::sortStrings(a);

    for (const string& s : a) {
        cout << s << '\n';
    }

    return 0;
}
#endif
