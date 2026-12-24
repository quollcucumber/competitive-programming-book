#pragma once
#include <bits/stdc++.h>
using namespace std;

// One generator for the whole program. The clock makes it different in every run.
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// A uniformly random integer in lo..hi, both inclusive.
long long randomInt(long long lo, long long hi) {
    return uniform_int_distribution<long long>(lo, hi)(rng);
}

// Puts a in a uniformly random order. std::shuffle(a.begin(), a.end(), rng) does the same.
template <class T>
void randomShuffle(vector<T>& a) {
    for (int i = (int)a.size() - 1; i > 0; i--) swap(a[i], a[randomInt(0, i)]);
}
