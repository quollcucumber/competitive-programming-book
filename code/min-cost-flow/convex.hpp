#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "min-cost-flow/mcmf.hpp"

// Edge u -> v on which x units cost f(x), for x = 0..k. Needs f(0) = 0 and
// f(1)-f(0) <= f(2)-f(1) <= ... (convex). f has k+1 values.
void addConvexEdge(MinCostFlow& net, int u, int v, const vector<long long>& f) {
    for (size_t x = 1; x < f.size(); x++) net.addEdge(u, v, 1, f[x] - f[x - 1]);
}
