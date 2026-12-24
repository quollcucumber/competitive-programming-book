#pragma once
#include <bits/stdc++.h>
using namespace std;

// Set of integers in [0, 2^B). next and prev are strict and return -1 if nothing is there.
// Create big ones with make_unique or new: they are far too large for the stack.
template <int B, bool Small = (B <= 6)> struct Veb;

template <int B> struct Veb<B, true> {  // up to 64 values: one machine word
    unsigned long long word = 0;
    bool empty() const { return word == 0; }
    int min() const { return word ? __builtin_ctzll(word) : -1; }
    int max() const { return word ? 63 - __builtin_clzll(word) : -1; }
    bool contains(int x) const { return word >> x & 1; }
    void insert(int x) { word |= 1ULL << x; }
    void erase(int x) { word &= ~(1ULL << x); }
    int next(int x) const {
        unsigned long long w = word & (~0ULL << x << 1);  // keep the bits above x
        return w ? __builtin_ctzll(w) : -1;
    }
    int prev(int x) const {
        unsigned long long w = word & ((1ULL << x) - 1);  // keep the bits below x
        return w ? 63 - __builtin_clzll(w) : -1;
    }
};

template <int B> struct Veb<B, false> {
    static constexpr int LOW = B / 2, HIGH = B - LOW;
    int mn = -1, mx = -1;               // mn is NOT stored in any cluster; mx is
    Veb<HIGH> summary;                  // which clusters are non-empty
    Veb<LOW> cluster[1 << HIGH];

    static int high(int x) { return x >> LOW; }
    static int low(int x) { return x & ((1 << LOW) - 1); }
    static int join(int h, int l) { return h << LOW | l; }

    bool empty() const { return mn == -1; }
    int min() const { return mn; }
    int max() const { return mx; }
    bool contains(int x) const {
        return x == mn || (mn != -1 && cluster[high(x)].contains(low(x)));
    }
    void insert(int x) {
        if (mn == -1) { mn = mx = x; return; }
        if (x == mn) return;
        if (x < mn) swap(x, mn);        // x becomes the minimum, the old one moves down
        if (x > mx) mx = x;
        int h = high(x);
        if (cluster[h].empty()) summary.insert(h);  // then the next line takes O(1)
        cluster[h].insert(low(x));
    }
    void erase(int x) {                 // does nothing if x is absent
        if (mn == mx) { if (x == mn) mn = mx = -1; return; }
        if (x == mn) {                  // pull the second smallest up, delete it below
            int h = summary.min();
            x = mn = join(h, cluster[h].min());
        }
        int h = high(x);
        cluster[h].erase(low(x));
        if (cluster[h].empty()) summary.erase(h);   // then the line above took O(1)
        if (x == mx) {
            int last = summary.max();
            mx = last == -1 ? mn : join(last, cluster[last].max());
        }
    }
    int next(int x) const {             // smallest element > x; needs 0 <= x < 2^B
        if (mn == -1 || x >= mx) return -1;
        if (x < mn) return mn;
        int h = high(x);
        if (low(x) < cluster[h].max()) return join(h, cluster[h].next(low(x)));
        h = summary.next(h);
        return join(h, cluster[h].min());
    }
    int prev(int x) const {             // largest element < x
        if (mn == -1 || x <= mn) return -1;
        int h = high(x), first = cluster[h].min();
        if (first != -1 && first < low(x)) return join(h, cluster[h].prev(low(x)));
        h = summary.prev(h);
        return h == -1 ? mn : join(h, cluster[h].max());  // mn is in no cluster
    }
};
