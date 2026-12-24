#pragma once
#include <bits/stdc++.h>
using namespace std;

// Normal play: whoever takes the last stone wins. pile[i] >= 0.
// Returns {i, s}: "reduce pile i to s stones" is a winning move. {-1, -1} if there is none.
pair<int, long long> nimMove(const vector<long long>& pile) {
    long long x = 0;
    for (long long p : pile) x ^= p;
    if (x == 0) return {-1, -1};
    for (int i = 0; i < (int)pile.size(); i++)
        if ((pile[i] ^ x) < pile[i]) return {i, pile[i] ^ x};  // the new XOR is 0
    return {-1, -1};  // never reached: some pile contains the top bit of x
}
