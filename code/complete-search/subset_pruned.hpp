#pragma once
#include <bits/stdc++.h>
using namespace std;

// The same count for numbers that are all >= 0. Cuts off hopeless branches.
struct SubsetCounter {
    vector<long long> a, rest;  // rest[i] = a[i] + a[i + 1] + ... + a[n - 1]
    long long count = 0;

    explicit SubsetCounter(vector<long long> numbers) : a(move(numbers)) {
        sort(a.rbegin(), a.rend());  // large numbers first
        rest.assign(a.size() + 1, 0);
        for (int i = (int)a.size() - 1; i >= 0; i--) rest[i] = rest[i + 1] + a[i];
    }

    // a[0..i-1] are decided. The numbers taken from the rest must add up to missing.
    void go(int i, long long missing) {
        if (missing < 0 || missing > rest[i]) return;
        if (i == (int)a.size()) { count++; return; }  // here missing == 0
        go(i + 1, missing - a[i]);  // take a[i]
        go(i + 1, missing);         // leave a[i]
    }
};

long long countSubsetsPruned(const vector<long long>& a, long long target) {
    SubsetCounter counter(a);
    counter.go(0, target);
    return counter.count;
}
