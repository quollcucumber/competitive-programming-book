#pragma once
#include <bits/stdc++.h>
using namespace std;

// One value occurs exactly once, every other value exactly three times. Returns the
// single value. Values must lie in 0 .. 2^31 - 1.
int onceAmongTriples(const vector<int>& a) {
    int answer = 0;
    for (int i = 0; i < 31; i++) {
        int ones = 0;  // how many numbers have bit i set
        for (int x : a) ones += x >> i & 1;
        if (ones % 3 == 1) answer |= 1 << i;
    }
    return answer;
}
