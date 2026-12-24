#pragma once
#include <bits/stdc++.h>
using namespace std;

using Nimber = unsigned long long;

Nimber nimMulSlow(Nimber a, Nimber b, int bits);
unsigned char nimTable[256][256];  // products of numbers below 256
const bool nimTableReady = [] {
    for (int a = 0; a < 256; a++)
        for (int b = 0; b < 256; b++) nimTable[a][b] = nimMulSlow(a, b, 8);
    return true;
}();

// Product of a and b, both below 2^bits. bits is 1, 2, 4, 8, ...
Nimber nimMulSlow(Nimber a, Nimber b, int bits) {
    if (a <= 1 || b <= 1) return a * b;
    int h = bits / 2;  // F = 2^h, a = a1*F + a0, b = b1*F + b0
    Nimber low = (Nimber(1) << h) - 1;
    Nimber a1 = a >> h, a0 = a & low, b1 = b >> h, b0 = b & low;
    auto mul = [&](Nimber x, Nimber y) -> Nimber {
        return nimTableReady && h <= 8 ? nimTable[x][y] : nimMulSlow(x, y, h);
    };
    Nimber lowLow = mul(a0, b0), highHigh = mul(a1, b1);
    Nimber high = mul(a1 ^ a0, b1 ^ b0) ^ lowLow;
    return (high << h) ^ lowLow ^ mul(highHigh, Nimber(1) << (h - 1));
}

Nimber nimMul(Nimber a, Nimber b) { return nimMulSlow(a, b, 64); }
