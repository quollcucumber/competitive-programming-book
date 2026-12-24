#pragma once
#include <bits/stdc++.h>
using namespace std;

// A secret 0..15 and yes/no questions where at most one reply is a lie.
// Question k (1..7) asks for the parity of some bits of the secret: ask(set) must return
// the parity of popcount(secret & set), except that one reply may be flipped.
template <class Ask>
int findWithOneLie(Ask ask) {
    // Positions 3, 5, 6, 7 carry the bits of the secret. Position 1, 2 and 4 carry checks.
    const int question[8] = {0, 0b1011, 0b1101, 0b0001, 0b1110, 0b0010, 0b0100, 0b1000};
    int reply[8], syndrome = 0;
    for (int k = 1; k <= 7; k++) {
        reply[k] = ask(question[k]);
        if (reply[k]) syndrome ^= k;
    }
    if (syndrome != 0) reply[syndrome] ^= 1;     // the position of the lie
    return reply[3] | reply[5] << 1 | reply[6] << 2 | reply[7] << 3;
}
