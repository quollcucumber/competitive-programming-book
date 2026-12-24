#pragma once
#include <bits/stdc++.h>
using namespace std;

// Box of X * Y * Z cells. Cell (x, y, z) of the input is stored in p at
// (x+1, y+1, z+1); the layers with a zero coordinate stay 0.
struct Prefix3D {
    int X, Y, Z;
    vector<long long> p;
    Prefix3D(int X, int Y, int Z)
        : X(X), Y(Y), Z(Z), p((size_t)(X + 1) * (Y + 1) * (Z + 1), 0) {}
    long long& at(int x, int y, int z) {
        return p[((size_t)x * (Y + 1) + y) * (Z + 1) + z];
    }
    void build() {                             // call once, after filling the cells
        for (int axis = 0; axis < 3; axis++)
            for (int x = 1; x <= X; x++)
                for (int y = 1; y <= Y; y++)
                    for (int z = 1; z <= Z; z++)
                        at(x, y, z) +=
                            at(x - (axis == 0), y - (axis == 1), z - (axis == 2));
    }
    // Cells with lo[d] <= coordinate d < hi[d] for each axis d (0-based cells).
    long long sum(array<int, 3> lo, array<int, 3> hi) {
        long long total = 0;
        for (int mask = 0; mask < 8; mask++) { // bit d set: take lo on axis d
            array<int, 3> c;
            for (int d = 0; d < 3; d++) c[d] = mask >> d & 1 ? lo[d] : hi[d];
            long long v = at(c[0], c[1], c[2]);
            total += __builtin_popcount(mask) % 2 ? -v : v;
        }
        return total;
    }
};
