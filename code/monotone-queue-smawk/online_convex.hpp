#pragma once
#include <bits/stdc++.h>
using namespace std;

// dp[0] = 0,  dp[i] = min over 0 <= j < i of dp[j] + cost(j, i),  for i = 1..n.
// cost satisfies the quadrangle inequality: newer candidates win at the far end.
// If from is given, (*from)[i] is set to the chosen j.
template <class Cost>
vector<long long> lineBreaks(int n, Cost cost, vector<int>* from = nullptr) {
    struct Piece { int j, from, to; };      // j is the best known choice for from..to
    vector<long long> dp(n + 1, 0);
    if (from) from->assign(n + 1, 0);
    deque<Piece> pieces{{0, 1, n}};
    auto value = [&](int j, int i) { return dp[j] + cost(j, i); };
    for (int i = 1; i <= n; i++) {
        while (pieces.front().to < i) pieces.pop_front();
        dp[i] = value(pieces.front().j, i);
        if (from) (*from)[i] = pieces.front().j;
        if (i == n) break;
        // Give candidate i every state where it is strictly better.
        int start = n + 1;                  // candidate i wins from start onwards
        while (!pieces.empty()) {
            Piece p = pieces.back();
            int first = max(p.from, i + 1);
            if (first <= p.to && value(i, first) >= value(p.j, first)) break;
            start = first;                  // i wins the whole piece
            pieces.pop_back();
        }
        if (!pieces.empty()) {
            Piece& p = pieces.back();
            int lo = max(p.from, i + 1), hi = p.to + 1;   // i loses at lo
            while (hi - lo > 1) {
                int mid = (lo + hi) / 2;
                (value(i, mid) < value(p.j, mid) ? hi : lo) = mid;
            }
            start = hi;
            p.to = hi - 1;
        }
        if (start <= n) pieces.push_back({i, start, n});
    }
    return dp;
}
