#pragma once
#include <bits/stdc++.h>
using namespace std;

// Misere play: whoever takes the last stone loses. pile[i] >= 0.
// Returns a winning move {i, new size of pile i}, or {-1, -1} if the position is lost.
// With no stones at all the player to move has already won; that also returns {-1, -1}.
pair<int, long long> misereNimMove(const vector<long long>& pile) {
    long long x = 0;
    int big = 0, ones = 0, last = -1;  // last: a pile to use, a big one if there is any
    for (int i = 0; i < (int)pile.size(); i++) {
        x ^= pile[i];
        if (pile[i] >= 2) { big++; last = i; }
        if (pile[i] == 1) { ones++; if (big == 0) last = i; }
    }
    if (big == 0) {                       // forced play: the parity decides
        if (ones == 0 || ones % 2 == 1) return {-1, -1};
        return {last, 0};
    }
    if (x == 0) return {-1, -1};
    if (big == 1) return {last, ones % 2 == 0 ? 1 : 0};  // leave an odd number of ones
    for (int i = 0; i < (int)pile.size(); i++)
        if ((pile[i] ^ x) < pile[i]) return {i, pile[i] ^ x};  // same as normal Nim
    return {-1, -1};
}
