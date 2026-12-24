#pragma once
#include <bits/stdc++.h>
using namespace std;

// Position of the leftmost minimum of a[l..r]. O(n) memory and preprocessing, O(1) query.
template <class T>
struct BitmaskRMQ {
    static constexpr int B = 32;
    vector<T> a;
    vector<unsigned> mask;              // mask[i]: stack after i, bit p = offset p
    vector<vector<int>> table;          // sparse table over blocks, storing positions
    int better(int i, int j) const { return a[j] < a[i] ? j : i; }    // needs i <= j

    BitmaskRMQ(const vector<T>& v) : a(v), mask(v.size()) {
        int n = a.size(), blocks = (n + B - 1) / B;
        table.push_back(vector<int>(blocks));
        for (int i = 0; i < n; i++) {
            unsigned m = i % B == 0 ? 0 : mask[i - 1];
            while (m != 0 && a[i / B * B + 31 - __builtin_clz(m)] > a[i])
                m ^= 1u << (31 - __builtin_clz(m));                   // pop the top
            mask[i] = m | 1u << (i % B);                              // push i
            table[0][i / B] = i / B * B + __builtin_ctz(mask[i]);     // bottom of the stack
        }
        for (int j = 1; (1 << j) <= blocks; j++) {
            table.push_back(vector<int>(blocks - (1 << j) + 1));
            for (int i = 0; i + (1 << j) <= blocks; i++)
                table[j][i] = better(table[j - 1][i], table[j - 1][i + (1 << (j - 1))]);
        }
    }
    int inside(int l, int r) const {    // l and r in one block
        return l + __builtin_ctz(mask[r] >> (l % B));
    }
    int query(int l, int r) const {     // 0 <= l <= r < n
        int x = l / B, y = r / B;
        if (x == y) return inside(l, r);
        int best = inside(l, x * B + B - 1);
        if (x + 1 < y) {
            int j = 31 - __builtin_clz(y - x - 1);
            best = better(best, better(table[j][x + 1], table[j][y - (1 << j)]));
        }
        return better(best, inside(y * B, r));
    }
};
