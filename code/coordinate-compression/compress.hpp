#pragma once
#include <bits/stdc++.h>
using namespace std;

// Keeps the different values in increasing order; the index of a value is its rank.
struct Compressor {
    vector<long long> values;
    Compressor(vector<long long> v) : values(move(v)) {
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
    }
    int size() const { return values.size(); }
    // Number of stored values smaller than x. If x is stored, this is its rank.
    int rank(long long x) const {
        return lower_bound(values.begin(), values.end(), x) - values.begin();
    }
};
