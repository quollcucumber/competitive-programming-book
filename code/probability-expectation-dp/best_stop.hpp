#pragma once
#include <bits/stdc++.h>
using namespace std;

// Roll a fair die with faces 1..sides at most `rolls` times. After any roll you may stop
// and get its value; the last roll must be kept. Best expected value. rolls >= 1.
double bestStop(int rolls, int sides) {
    double later = 0;                        // value of having no roll left
    for (int k = 1; k <= rolls; k++) {
        double sum = 0;
        for (int x = 1; x <= sides; x++) sum += max<double>(x, later);
        later = sum / sides;                 // value of having k rolls left
    }
    return later;
}
