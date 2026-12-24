#pragma once
#include <bits/stdc++.h>
using namespace std;

// Multiset of integers in [0, 2^bits). Each node counts the keys below it.
struct CountTrie {
    int bits;
    vector<array<int, 2>> child{{0, 0}, {0, 0}};  // node 0 is empty, node 1 is the root
    vector<int> cnt{0, 0};
    explicit CountTrie(int bits_) : bits(bits_) {}

    void add(long long x, int delta) {  // delta = +1 inserts, -1 removes a present key
        int t = 1;
        cnt[t] += delta;
        for (int b = bits - 1; b >= 0; b--) {
            int side = x >> b & 1;
            if (!child[t][side]) {
                child[t][side] = cnt.size();
                child.push_back({0, 0});
                cnt.push_back(0);
            }
            t = child[t][side];
            cnt[t] += delta;
        }
    }
    int countLess(long long x) const {  // needs 0 <= x < 2^bits
        int t = 1, answer = 0;
        for (int b = bits - 1; b >= 0; b--) {
            int side = x >> b & 1;
            if (side == 1) answer += cnt[child[t][0]];  // these have a 0 where x has a 1
            t = child[t][side];
        }
        return answer;
    }
    long long kth(int k) const {  // 0-based, needs 0 <= k < cnt[1]
        int t = 1;
        long long x = 0;
        for (int b = bits - 1; b >= 0; b--) {
            int zeros = cnt[child[t][0]], side = k >= zeros;
            if (side == 1) k -= zeros;
            x = 2 * x + side;
            t = child[t][side];
        }
        return x;
    }
};
