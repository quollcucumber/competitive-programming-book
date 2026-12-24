#pragma once
#include <bits/stdc++.h>
using namespace std;

// Fischer-Heun: blocks with the same Cartesian tree share one table of answers.
template <class T>
struct ShapeRMQ {
    int n, B;
    vector<T> a;
    vector<int> shape;                  // shape number of each block
    vector<unsigned char> answer;       // answer[(shape * B + l) * B + r]
    vector<vector<int>> table;          // sparse table over blocks, storing positions
    int better(int i, int j) const { return a[j] < a[i] ? j : i; }

    ShapeRMQ(const vector<T>& v) : n(v.size()), B(1), a(v) {
        while ((1LL << (4 * (B + 1))) <= n) B++;          // B is about log2(n) / 4
        answer.assign(((size_t)1 << (2 * B)) * B * B, 255);
        int blocks = (n + B - 1) / B;
        table.push_back(vector<int>(blocks));
        for (int b = 0; b < blocks; b++) {
            int start = b * B, len = min(B, n - start), code = 0;
            vector<int> st;
            for (int i = 0; i < len; i++) {
                while (!st.empty() && a[start + st.back()] > a[start + i])
                    st.pop_back(), code = code * 2;       // a pop writes 0
                st.push_back(i), code = code * 2 + 1;     // a push writes 1
            }
            if (len < B) code = 0;    // no full block has code 0, so the short one is alone
            shape.push_back(code);
            auto* ans = &answer[(size_t)code * B * B];
            if (ans[0] == 255)                            // first block with this shape
                for (int l = 0; l < len; l++)
                    for (int r = l, best = l; r < len; r++) {
                        if (a[start + r] < a[start + best]) best = r;
                        ans[l * B + r] = best;
                    }
            table[0][b] = start + ans[len - 1];
        }
        for (int j = 1; (1 << j) <= blocks; j++) {
            table.push_back(vector<int>(blocks - (1 << j) + 1));
            for (int i = 0; i + (1 << j) <= blocks; i++)
                table[j][i] = better(table[j - 1][i], table[j - 1][i + (1 << (j - 1))]);
        }
    }
    int inside(int b, int l, int r) const {
        return b * B + answer[((size_t)shape[b] * B + l) * B + r];
    }
    int query(int l, int r) const {     // 0 <= l <= r < n; leftmost minimum
        int x = l / B, y = r / B;
        if (x == y) return inside(x, l % B, r % B);
        int best = inside(x, l % B, B - 1);
        if (x + 1 < y) {
            int j = 31 - __builtin_clz(y - x - 1);
            best = better(best, better(table[j][x + 1], table[j][y - (1 << j)]));
        }
        return better(best, inside(y, 0, r % B));
    }
};
