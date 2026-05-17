#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace a1r {

const int RADIX = 256;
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

vector<int> countCharacters(const vector<string>& a, int left, int right, int depth) {
    vector<int> count(RADIX + 2, 0);
    for (int i = left; i < right; ++i) {
        ++charComparisons;
        ++count[charAt(a[i], depth) + 2];
    }

    for (int r = 0; r < RADIX + 1; ++r) {
        count[r + 1] += count[r];
    }
    return count;
}

void distributeByCharacter(vector<string>& a,
                           vector<string>& buffer,
                           vector<int>& count,
                           int left,
                           int right,
                           int depth) {
    for (int i = left; i < right; ++i) {
        int c = charAt(a[i], depth);
        buffer[left + count[c + 1]++] = a[i];
    }
}

void copyBack(vector<string>& a, const vector<string>& buffer, int left, int right) {
    for (int i = left; i < right; ++i) {
        a[i] = buffer[i];
    }
}

void msdRadixSort(vector<string>& a,
                  vector<string>& buffer,
                  int left,
                  int right,
                  int depth);

void sortBuckets(vector<string>& a,
                 vector<string>& buffer,
                 const vector<int>& start,
                 int left,
                 int depth) {
    for (int r = 1; r < RADIX + 1; ++r) {
        int bucketLeft = left + start[r];
        int bucketRight = left + start[r + 1];
        if (bucketRight - bucketLeft > 1) {
            msdRadixSort(a, buffer, bucketLeft, bucketRight, depth + 1);
        }
    }
}

void msdRadixSort(vector<string>& a,
                  vector<string>& buffer,
                  int left,
                  int right,
                  int depth) {
    if (right - left <= 1) {
        return;
    }

    vector<int> count = countCharacters(a, left, right, depth);
    vector<int> start = count;
    distributeByCharacter(a, buffer, count, left, right, depth);
    copyBack(a, buffer, left, right);
    sortBuckets(a, buffer, start, left, depth);
}

void sortStrings(vector<string>& a) {
    int size = a.size();
    vector<string> buffer(a.size());
    msdRadixSort(a, buffer, 0, size, 0);
}

}  // namespace a1r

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

    a1r::sortStrings(a);

    for (const string& s : a) {
        cout << s << '\n';
    }

    return 0;
}
#endif
