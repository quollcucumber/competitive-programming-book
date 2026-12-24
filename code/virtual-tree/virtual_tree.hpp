#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "lca/euler_lca.hpp"

// vertex[0] is the top. parent[i] is an index into vertex, parent[0] = -1, and
// parent[i] < i, so a loop from the back sees children before parents.
struct VirtualTree {
    vector<int> vertex, parent;
};

// keys: at least one vertex, all different. O(k log k) for k keys.
VirtualTree buildBySorting(const DfsLca& t, vector<int> keys) {
    auto byPos = [&](int a, int b) { return t.pos[a] < t.pos[b]; };
    sort(keys.begin(), keys.end(), byPos);
    int k = keys.size();
    for (int i = 0; i + 1 < k; i++) keys.push_back(t.lca(keys[i], keys[i + 1]));
    sort(keys.begin(), keys.end(), byPos);
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    map<int, int> index;
    vector<int> parent(keys.size(), -1);
    for (int i = 0; i < (int)keys.size(); i++) {
        if (i > 0) parent[i] = index[t.lca(keys[i - 1], keys[i])];
        index[keys[i]] = i;
    }
    return {keys, parent};
}
