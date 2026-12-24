#pragma once
#include <bits/stdc++.h>
using namespace std;

// Finds a shortest list 1 = c[0] < c[1] < ... < c[k] = target in which every number after
// the first is a sum of two earlier ones (possibly the same one twice). Needs target >= 1.
struct AdditionChain {
    long long target;
    vector<long long> chain = {1};

    explicit AdditionChain(long long t) : target(t) {}

    bool extend(int additionsLeft) {
        long long last = chain.back();
        if (last == target) return true;
        if (additionsLeft == 0) return false;
        if (last << additionsLeft < target) return false;  // even doubling is too slow
        for (int i = (int)chain.size() - 1; i >= 0; i--)
            for (int j = i; j >= 0; j--) {
                long long next = chain[i] + chain[j];
                if (next <= last) break;  // smaller j only gives smaller sums
                if (next > target) continue;
                chain.push_back(next);
                if (extend(additionsLeft - 1)) return true;
                chain.pop_back();
            }
        return false;
    }

    vector<long long> solve() {
        for (int limit = 0; !extend(limit); limit++) {}
        return chain;
    }
};
