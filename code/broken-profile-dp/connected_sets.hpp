#pragma once
#include <bits/stdc++.h>
using namespace std;

// Non-empty connected sets of free cells ('.'), joined by sides. At most 16 columns.
long long countConnectedSets(const vector<string>& grid) {
    int rows = grid.size(), m = grid[0].size();
    using Labels = array<char, 16>;                 // 0 = not chosen, else component number
    auto encode = [&](const Labels& a) {            // number components by first appearance
        array<char, 18> name{};
        char used = 0;
        unsigned long long key = 0;
        for (int j = 0; j < m; j++) {
            if (a[j] && !name[a[j]]) name[a[j]] = ++used;
            key |= (unsigned long long)name[a[j]] << (4 * j);
        }
        return key;
    };
    long long answer = 0;
    unordered_map<unsigned long long, long long> f{{0, 1}}, g;   // 0: nothing chosen yet
    for (int i = 0; i < rows; i++) for (int j = 0; j < m; j++) {
        g.clear();
        for (auto [key, ways] : f) {
            Labels a{};
            int components = 0, sameAsUp = 0;
            for (int c = 0; c < m; c++) {
                a[c] = key >> (4 * c) & 15;
                components = max(components, (int)a[c]);
            }
            char up = a[j], left = j ? a[j - 1] : 0;
            for (int c = 0; c < m; c++) sameAsUp += a[c] == up;

            Labels b = a;                                        // leave the cell out
            b[j] = 0;
            if (up == 0 || sameAsUp > 1) g[encode(b)] += ways;
            else if (components == 1) answer += ways;            // the set is finished here

            if (grid[i][j] != '.') continue;                     // put the cell in
            b = a;
            b[j] = up ? up : left ? left : 17;
            if (up && left && up != left)
                for (int c = 0; c < m; c++) if (b[c] == left) b[c] = up;
            g[encode(b)] += ways;
        }
        swap(f, g);
    }
    for (auto [key, ways] : f) {
        int components = 0;
        for (int c = 0; c < m; c++) components = max(components, int(key >> (4 * c) & 15));
        if (components == 1) answer += ways;
    }
    return answer;
}
