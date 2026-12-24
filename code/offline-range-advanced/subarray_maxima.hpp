#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "offline-range-advanced/history_sum.hpp"

// For each query [L, R]: the sum of max(v[l..r]) over all L <= l <= r <= R.
vector<long long> sumOfMaxima(const vector<int>& v, const vector<pair<int, int>>& queries) {
    int n = v.size();
    vector<vector<int>> at(n);                        // queries grouped by right end
    for (int i = 0; i < (int)queries.size(); i++) at[queries[i].second].push_back(i);
    vector<long long> answer(queries.size());
    HistorySum tree(n);                      // a[l] = max(v[l..r]) for the current r
    vector<int> st;                                   // positions with decreasing values
    for (int r = 0; r < n; r++) {
        while (!st.empty() && v[st.back()] <= v[r]) {
            int j = st.back(); st.pop_back();
            tree.add(st.empty() ? 0 : st.back() + 1, j, v[r] - v[j]);
        }
        st.push_back(r);
        tree.add(r, r, v[r]);
        tree.tick();
        for (int i : at[r]) answer[i] = tree.query(queries[i].first, r);
    }
    return answer;
}
