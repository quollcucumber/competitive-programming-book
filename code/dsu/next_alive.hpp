#pragma once
#include <bits/stdc++.h>
using namespace std;

// Positions 0..n-1 start alive and can be removed. Position n is a sentinel.
struct NextAlive {
    vector<int> jump;  // jump[i] == i if i is alive, else some position further right

    explicit NextAlive(int n) : jump(n + 1) { iota(jump.begin(), jump.end(), 0); }
    int next(int i) {  // smallest alive position >= i, or n if there is none
        int r = i;
        while (jump[r] != r) r = jump[r];
        while (jump[i] != r) i = exchange(jump[i], r);  // point the whole path at r
        return r;
    }
    void remove(int i) { jump[i] = next(i + 1); }  // i must be alive and < n
};

// Strokes (l, r, colour) paint cells l..r-1 in the given order, each over the last.
// Returns the final colours; unpainted cells get 0.
vector<int> finalColours(int n, const vector<array<int, 3>>& strokes) {
    vector<int> colour(n, 0);
    NextAlive cells(n);  // alive = not yet decided
    for (int s = (int)strokes.size() - 1; s >= 0; s--) {  // latest stroke first
        auto [l, r, c] = strokes[s];
        for (int i = cells.next(l); i < r; i = cells.next(i)) {
            colour[i] = c;
            cells.remove(i);
        }
    }
    return colour;
}
