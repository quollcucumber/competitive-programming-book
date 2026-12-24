#pragma once
#include <bits/stdc++.h>
using namespace std;

// Closed loops that visit every free cell ('.') exactly once. Up to 20 columns fit in
// the key. The count itself must fit in long long, or reduce it modulo something.
long long countSingleLoops(const vector<string>& grid) {
    int rows = grid.size(), m = grid[0].size(), lastI = -1, lastJ = -1;
    for (int i = 0; i < rows; i++) for (int j = 0; j < m; j++)
        if (grid[i][j] == '.') lastI = i, lastJ = j;
    auto isFree = [&](int i, int j) { return i < rows && j < m && grid[i][j] == '.'; };
    // Edge k uses bits 2k and 2k+1: 0 = no line, 1 = "(", 2 = ")".
    auto get = [](long long s, int k) { return int(s >> (2 * k) & 3); };
    auto put = [&](long long s, int k, int v) {
        return (s & ~(3LL << (2 * k))) | ((long long)v << (2 * k));
    };
    // Position of the bracket that matches the one at k.
    auto match = [&](long long s, int k) {
        int dir = get(s, k) == 1 ? 1 : -1, depth = 0;
        for (;; k += dir) {
            if (get(s, k) == 1) depth++;
            if (get(s, k) == 2) depth--;
            if (depth == 0) return k;
        }
    };
    long long answer = 0;
    unordered_map<long long, long long> f{{0, 1}}, g;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < m; j++) {
            g.clear();
            for (auto [s, ways] : f) {
                int left = get(s, j), up = get(s, j + 1);
                long long rest = put(put(s, j, 0), j + 1, 0);
                auto down = [&](int v) {
                    if (isFree(i + 1, j)) g[put(rest, j, v)] += ways;
                };
                auto right = [&](int v) {
                    if (isFree(i, j + 1)) g[put(rest, j + 1, v)] += ways;
                };
                if (grid[i][j] != '.') {
                    if (left == 0 && up == 0) g[rest] += ways;
                } else if (left == 0 && up == 0) {          // a new piece: down and right
                    if (isFree(i + 1, j) && isFree(i, j + 1))
                        g[put(put(rest, j, 1), j + 1, 2)] += ways;
                } else if (left == 0 || up == 0) {          // continue one line
                    down(left + up);
                    right(left + up);
                } else if (left == 1 && up == 2) {          // the two ends of one piece
                    if (rest == 0 && i == lastI && j == lastJ) answer += ways;
                } else if (left == 1 && up == 1) {     // "((": its partner becomes "("
                    g[put(rest, match(s, j + 1), 1)] += ways;
                } else if (left == 2 && up == 2) {     // "))": its partner becomes ")"
                    g[put(rest, match(s, j), 2)] += ways;
                } else {                                    // ")(": partners match up
                    g[rest] += ways;
                }
            }
            swap(f, g);
        }
        g.clear();
        for (auto [s, ways] : f) g[s << 2] += ways;         // first edge of the next row
        swap(f, g);
    }
    return answer;
}
