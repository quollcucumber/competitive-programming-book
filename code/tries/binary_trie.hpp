#pragma once
#include <bits/stdc++.h>
using namespace std;

struct BinaryTrie {                        // multiset of integers 0 <= x < 2^B
    static const int B = 30;
    vector<array<int, 2>> child{{0, 0}};
    vector<int> cnt{0};                    // numbers present below each node

    void update(int x, int delta) {        // +1 inserts x, -1 deletes one copy
        int v = 0;
        cnt[0] += delta;
        for (int b = B - 1; b >= 0; b--) {
            int c = x >> b & 1;
            if (!child[v][c]) {
                child[v][c] = cnt.size();
                child.push_back({0, 0});
                cnt.push_back(0);
            }
            v = child[v][c];
            cnt[v] += delta;
        }
    }
    int maxXor(int x) const {              // largest x ^ y. Must not be empty.
        int v = 0, best = 0;
        for (int b = B - 1; b >= 0; b--) {
            int want = !(x >> b & 1);
            if (cnt[child[v][want]] > 0 && child[v][want]) best |= 1 << b;
            else want ^= 1;
            v = child[v][want];
        }
        return best;
    }
    int countXorBelow(int x, int limit) const {   // how many y have x ^ y < limit
        if (limit >= 1 << B) return cnt[0];
        int v = 0, total = 0;
        for (int b = B - 1; b >= 0; b--) {
            int xb = x >> b & 1;
            if (limit >> b & 1) {
                if (child[v][xb]) total += cnt[child[v][xb]];   // xor bit 0: all smaller
                v = child[v][xb ^ 1];
            } else v = child[v][xb];
            if (!v) break;
        }
        return total;
    }
};
