#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of (x, y, z) with x, y, z >= 0 and 3x + 5y + 7z == n.
long long countThreeLoops(int n) {  // O(n^3)
    long long count = 0;
    for (int x = 0; 3 * x <= n; x++)
        for (int y = 0; 5 * y <= n; y++)
            for (int z = 0; 7 * z <= n; z++)
                if (3 * x + 5 * y + 7 * z == n) count++;
    return count;
}

long long countTwoLoops(int n) {  // O(n^2)
    long long count = 0;
    for (int x = 0; 3 * x <= n; x++)
        for (int y = 0; 3 * x + 5 * y <= n; y++)
            if ((n - 3 * x - 5 * y) % 7 == 0) count++;  // z is forced
    return count;
}
