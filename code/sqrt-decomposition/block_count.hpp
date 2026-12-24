#pragma once
#include <bits/stdc++.h>
using namespace std;

// Range add; count the elements of a range that are smaller than x.
struct BlockCount {
    int n, B;
    vector<long long> a, sorted, add;  // sorted: each block of a in increasing order
    BlockCount(const vector<long long>& v, int B)
        : n(v.size()), B(B), a(v), sorted(v), add(n / B + 1) {
        for (int b = 0; b * B < n; b++) resort(b);
    }
    void resort(int b) {
        int l = b * B, r = min(n, l + B);
        copy(a.begin() + l, a.begin() + r, sorted.begin() + l);
        sort(sorted.begin() + l, sorted.begin() + r);
    }
    void update(int l, int r, long long x) {
        while (l < r) {
            int b = l / B, end = min(r, (b + 1) * B);
            if (l == b * B && end == l + B) {
                add[b] += x;  // the order inside the block does not change
                l = end;
            } else {
                for (; l < end; l++) a[l] += x;
                resort(b);
            }
        }
    }
    int countLess(int l, int r, long long x) const {
        int res = 0;
        while (l < r) {
            int b = l / B, end = min(r, (b + 1) * B);
            if (l == b * B && end == l + B) {
                auto first = sorted.begin() + l;
                res += lower_bound(first, first + B, x - add[b]) - first;
                l = end;
            } else {
                for (; l < end; l++) res += a[l] + add[b] < x;
            }
        }
        return res;
    }
};
