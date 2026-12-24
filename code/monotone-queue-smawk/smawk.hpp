#pragma once
#include <bits/stdc++.h>
using namespace std;

// Leftmost minimum of every row of a totally monotone matrix with rows 0..n-1 and
// columns 0..m-1, m >= 1. at(r, c) returns an entry. Uses O(n + m) calls of at.
template <class At>
vector<int> rowMinima(int n, int m, At at) {
    vector<int> answer(n), rows(n), cols(m);
    iota(rows.begin(), rows.end(), 0);
    iota(cols.begin(), cols.end(), 0);
    auto solve = [&](auto&& self, const vector<int>& R, const vector<int>& C) -> void {
        if (R.empty()) return;
        // Reduce: keep at most |R| columns, among them the best one of every row.
        vector<int> keep;
        for (int c : C) {
            while (!keep.empty()) {
                int r = R[keep.size() - 1];
                if (at(r, keep.back()) <= at(r, c)) break;
                keep.pop_back();
            }
            if (keep.size() < R.size()) keep.push_back(c);
        }
        // Recurse on every second row: positions 1, 3, 5, ...
        vector<int> odd;
        for (size_t i = 1; i < R.size(); i += 2) odd.push_back(R[i]);
        self(self, odd, keep);
        // Fill in positions 0, 2, 4, ... between the answers of their neighbours.
        size_t k = 0;
        for (size_t i = 0; i < R.size(); i += 2) {
            int last = i + 1 < R.size() ? answer[R[i + 1]] : keep.back();
            int best = keep[k];
            while (keep[k] != last) {
                k++;
                if (at(R[i], keep[k]) < at(R[i], best)) best = keep[k];
            }
            answer[R[i]] = best;
        }
    };
    solve(solve, rows, cols);
    return answer;
}
