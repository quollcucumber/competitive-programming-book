#pragma once
#include <bits/stdc++.h>
using namespace std;

// Answers min(a[l..r]) for all queries (l, r), 0 <= l <= r < n, read in advance.
vector<long long> offlineMinima(const vector<long long>& a,
                                const vector<pair<int, int>>& queries) {
    int n = a.size();
    vector<vector<int>> endingAt(n);
    for (int q = 0; q < (int)queries.size(); q++) endingAt[queries[q].second].push_back(q);
    vector<long long> ans(queries.size());
    vector<int> st;  // positions whose value is smaller than everything after them so far
    for (int r = 0; r < n; r++) {
        while (!st.empty() && a[st.back()] >= a[r]) st.pop_back();
        st.push_back(r);
        for (int q : endingAt[r])  // the first stack position >= l holds the minimum
            ans[q] = a[*lower_bound(st.begin(), st.end(), queries[q].first)];
    }
    return ans;
}
