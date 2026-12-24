#pragma once
#include <bits/stdc++.h>
using namespace std;

// A row of 2^k coins, coin[i] is 0 or 1. The sender flips exactly one coin and so
// tells the receiver a number from 0 to 2^k - 1.
int readMessage(const vector<int>& coin) {
    int x = 0;
    for (int i = 0; i < (int)coin.size(); i++) if (coin[i]) x ^= i;
    return x;
}
int coinToFlip(const vector<int>& coin, int message) {
    return readMessage(coin) ^ message;
}
