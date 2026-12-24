#pragma once
#include <bits/stdc++.h>
using namespace std;

// bit[0] is the lowest digit. Adds 1 and returns the number of digits that changed.
// The value must stay below 2^bit.size().
int increment(vector<int>& bit) {
    size_t i = 0;
    while (bit[i] == 1) bit[i++] = 0;  // 1 + 1 = 10 in binary: write 0, carry 1
    bit[i] = 1;
    return (int)i + 1;
}
