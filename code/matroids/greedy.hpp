#pragma once
#include <bits/stdc++.h>
using namespace std;

// Independent set of largest total weight. Elements of weight <= 0 are never taken.
template <class Matroid>
vector<int> heaviestIndependentSet(Matroid& m, const vector<long long>& weight) {
    vector<int> order(weight.size()), chosen;
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) { return weight[x] > weight[y]; });
    m.clear();
    for (int x : order)
        if (weight[x] > 0 && m.canAdd(x)) {
            m.add(x);
            chosen.push_back(x);
        }
    return chosen;
}
