#pragma once
#include <bits/stdc++.h>
using namespace std;

// Same recurrence, but cost satisfies the reversed quadrangle inequality:
// once a newer candidate stops being strictly better, it never is again.
template <class Cost>
vector<long long> lineBreaksConcave(int n, Cost cost) {
    struct Piece { int j, to; };            // the top of the stack covers the next states
    vector<long long> dp(n + 1, 0);
    vector<Piece> st{{0, n}};
    auto value = [&](int j, int i) { return dp[j] + cost(j, i); };
    for (int i = 1; i <= n; i++) {
        dp[i] = value(st.back().j, i);
        if (i == n) break;
        if (st.back().to == i) st.pop_back();
        if (value(i, i + 1) >= value(st.back().j, i + 1)) continue;   // i is never useful
        int lo = i + 1;                     // last state where i is known to win
        while (!st.empty() && value(i, st.back().to) < value(st.back().j, st.back().to)) {
            lo = st.back().to;              // i beats this whole piece
            st.pop_back();
        }
        if (!st.empty()) {
            int hi = st.back().to;          // i loses here
            while (hi - lo > 1) {
                int mid = (lo + hi) / 2;
                (value(i, mid) < value(st.back().j, mid) ? lo : hi) = mid;
            }
        }
        st.push_back({i, lo});
    }
    return dp;
}
