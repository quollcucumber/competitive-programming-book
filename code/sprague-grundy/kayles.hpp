#pragma once
#include <bits/stdc++.h>
using namespace std;

// g[n] for a row of n pins, n <= limit. A move knocks down 1 pin or 2 neighbouring pins.
vector<int> kaylesGrundy(int limit) {
    vector<int> g(limit + 1, 0);
    vector<int> seen(1, 0);  // seen[x] == n: value x was reached from a row of n pins
    for (int n = 1; n <= limit; n++) {
        for (int take = 1; take <= 2; take++)
            for (int a = 0; a + take <= n; a++) {
                int x = g[a] ^ g[n - take - a];  // two separate rows are left
                if (x >= (int)seen.size()) seen.resize(x + 1, 0);
                seen[x] = n;
            }
        while (g[n] < (int)seen.size() && seen[g[n]] == n) g[n]++;
    }
    return g;
}

// For a game where a move removes at most `take` cells from a row and leaves at most two
// rows. Returns the smallest {start, period} that the table proves to hold for ever,
// or {-1, -1} if g is too short to prove anything.
pair<int, int> provenPeriod(const vector<int>& g, int take) {
    int size = g.size();
    pair<int, int> best = {-1, -1};
    for (int p = 1; p < size; p++) {
        int start = size - p;  // smallest s with g[n] == g[n+p] for all s <= n < size - p
        while (start > 0 && g[start - 1] == g[start - 1 + p]) start--;
        if (2LL * start + p + take > size - p) continue;  // not enough evidence
        if (best.first == -1 || start < best.first) best = {start, p};
    }
    return best;
}
