#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace a1m {

long long charComparisons = 0;

void resetStats() {
    charComparisons = 0;
}

struct Entry {
    string value;
    int lcpWithPrevious = 0;
};

struct MergeState {
    int leftIndex = 0;
    int rightIndex = 0;
    int outputIndex = 0;
    int leftLcp = 0;
    int rightLcp = 0;
    bool hasPreviousOutput = false;
};

struct MergeDecision {
    bool takeLeft = false;
    int lcpBetween = 0;
};

int compareFrom(const string& a, const string& b, int start, int& lcp) {
    int i = start;
    int aSize = a.size();
    int bSize = b.size();

    while (i < aSize && i < bSize) {
        ++charComparisons;
        if (a[i] != b[i]) {
            break;
        }
        ++i;
    }

    lcp = i;
    if (i == aSize && i == bSize) {
        return 0;
    }
    if (i == aSize) {
        return -1;
    }
    if (i == bSize) {
        return 1;
    }
    return (a[i] < b[i]) ? -1 : 1;
}

MergeDecision chooseMergeSide(const vector<Entry>& a, const MergeState& state) {
    MergeDecision decision;

    if (state.hasPreviousOutput && state.leftLcp != state.rightLcp) {
        decision.takeLeft = state.leftLcp > state.rightLcp;
        decision.lcpBetween = min(state.leftLcp, state.rightLcp);
        return decision;
    }

    int start = state.hasPreviousOutput ? state.leftLcp : 0;
    int comparison = compareFrom(
        a[state.leftIndex].value,
        a[state.rightIndex].value,
        start,
        decision.lcpBetween
    );

    decision.takeLeft = comparison <= 0;
    return decision;
}

void appendFromRun(const vector<Entry>& a,
                   vector<Entry>& buffer,
                   MergeState& state,
                   int& runIndex,
                   int& runLcp,
                   int runEnd) {
    buffer[state.outputIndex] = a[runIndex];
    buffer[state.outputIndex].lcpWithPrevious =
        state.hasPreviousOutput ? runLcp : 0;

    ++state.outputIndex;
    ++runIndex;
    state.hasPreviousOutput = true;
    runLcp = (runIndex < runEnd)
        ? a[runIndex].lcpWithPrevious
        : 0;
}

void mergeRuns(vector<Entry>& a,
               vector<Entry>& buffer,
               int left,
               int middle,
               int right) {
    MergeState state;
    state.leftIndex = left;
    state.rightIndex = middle;
    state.outputIndex = left;

    while (state.leftIndex < middle && state.rightIndex < right) {
        MergeDecision decision = chooseMergeSide(a, state);
        if (decision.takeLeft) {
            appendFromRun(a, buffer, state, state.leftIndex, state.leftLcp, middle);
            state.rightLcp = decision.lcpBetween;
        } else {
            appendFromRun(a, buffer, state, state.rightIndex, state.rightLcp, right);
            state.leftLcp = decision.lcpBetween;
        }
    }

    while (state.leftIndex < middle) {
        appendFromRun(a, buffer, state, state.leftIndex, state.leftLcp, middle);
    }

    while (state.rightIndex < right) {
        appendFromRun(a, buffer, state, state.rightIndex, state.rightLcp, right);
    }

    for (int pos = left; pos < right; ++pos) {
        a[pos] = buffer[pos];
    }
}

void stringMergeSort(vector<Entry>& a, vector<Entry>& buffer, int left, int right) {
    if (right - left <= 1) {
        return;
    }

    int middle = left + (right - left) / 2;
    stringMergeSort(a, buffer, left, middle);
    stringMergeSort(a, buffer, middle, right);
    mergeRuns(a, buffer, left, middle, right);
}

vector<Entry> makeEntries(const vector<string>& values) {
    vector<Entry> entries(values.size());
    for (size_t i = 0; i < values.size(); ++i) {
        entries[i].value = values[i];
    }
    return entries;
}

void writeValuesBack(vector<string>& values, const vector<Entry>& entries) {
    for (size_t i = 0; i < values.size(); ++i) {
        values[i] = entries[i].value;
    }
}

void sortStrings(vector<string>& values) {
    vector<Entry> entries = makeEntries(values);
    vector<Entry> buffer(entries.size());
    int size = entries.size();

    stringMergeSort(entries, buffer, 0, size);
    writeValuesBack(values, entries);
}

}  // namespace a1m

#ifndef STRING_SORT_SUBMISSION_NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> a(n);
    for (string& value : a) {
        cin >> value;
    }

    a1m::sortStrings(a);

    for (const string& value : a) {
        cout << value << '\n';
    }

    return 0;
}
#endif
