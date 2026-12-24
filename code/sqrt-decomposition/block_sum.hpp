#pragma once
#include <bits/stdc++.h>
using namespace std;

// Range add, range sum with blocks of B positions. Ranges are half-open.
struct BlockSum {
    int n, B;
    vector<long long> a, sum, add;  // true value of position i: a[i] + add[i / B]
    explicit BlockSum(const vector<long long>& v)
        : n(v.size()), B(max(1, (int)sqrt(n))), a(v), sum(n / B + 1), add(n / B + 1) {
        for (int i = 0; i < n; i++) sum[i / B] += a[i];
    }
    void update(int l, int r, long long x) {
        while (l < r) {
            int b = l / B, end = min(r, (b + 1) * B);
            if (l == b * B && end == l + B) {  // the whole block
                add[b] += x;
                sum[b] += x * B;
                l = end;
            } else {
                for (; l < end; l++) a[l] += x, sum[b] += x;
            }
        }
    }
    long long query(int l, int r) const {
        long long res = 0;
        while (l < r) {
            int b = l / B, end = min(r, (b + 1) * B);
            if (l == b * B && end == l + B) {
                res += sum[b];
                l = end;
            } else {
                for (; l < end; l++) res += a[l] + add[b];
            }
        }
        return res;
    }
};
