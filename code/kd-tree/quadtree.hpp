#pragma once
#include <bits/stdc++.h>
using namespace std;

// Points with weights in the square [0, 2^LOG) x [0, 2^LOG). Queries are half-open.
struct QuadTree {
    struct Node { array<int, 4> kid{}; long long sum = 0; };    // kid 0: does not exist
    vector<Node> t{2};                                          // node 1 is the root
    int LOG;

    QuadTree(int log) : LOG(log) {}
    void add(int x, int y, long long w) {
        int v = 1;
        t[v].sum += w;
        for (int b = LOG - 1; b >= 0; b--) {
            int q = (x >> b & 1) + 2 * (y >> b & 1);            // which quarter
            if (!t[v].kid[q]) {
                t[v].kid[q] = t.size();
                t.emplace_back();
            }
            v = t[v].kid[q];
            t[v].sum += w;
        }
    }
    // Sum over x1 <= x < x2, y1 <= y < y2.
    long long sum(int x1, int y1, int x2, int y2) {
        return go(1, 0, 0, 1 << LOG, x1, y1, x2, y2);
    }
    // v is the square with lower left corner (x, y) and side s.
    long long go(int v, int x, int y, int s, int x1, int y1, int x2, int y2) {
        if (!v || x2 <= x || x + s <= x1 || y2 <= y || y + s <= y1) return 0;
        if (x1 <= x && x + s <= x2 && y1 <= y && y + s <= y2) return t[v].sum;
        long long res = 0;
        s /= 2;
        for (int q = 0; q < 4; q++)
            res += go(t[v].kid[q], x + (q & 1) * s, y + (q >> 1) * s, s, x1, y1, x2, y2);
        return res;
    }
};
