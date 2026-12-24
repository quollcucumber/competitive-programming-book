#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "virtual-tree/virtual_tree.hpp"

// Same tree in one sweep. Here the pairs (parent, child) are listed so that every pair
// below a vertex comes before the pair that joins it to its own parent.
// Returns the top vertex. keys: at least one vertex, all different.
int buildWithStack(const DfsLca& t, vector<int> keys, vector<pair<int, int>>& edges) {
    sort(keys.begin(), keys.end(), [&](int a, int b) { return t.pos[a] < t.pos[b]; });
    edges.clear();
    vector<int> chain{keys[0]};  // from the top down to the newest vertex
    auto popInto = [&](int above) {  // the last vertex is finished: join it and drop it
        edges.push_back({above, chain.back()});
        chain.pop_back();
    };
    for (int i = 1; i < (int)keys.size(); i++) {
        int l = t.lca(chain.back(), keys[i]);
        while (chain.size() >= 2 && t.pos[chain[chain.size() - 2]] >= t.pos[l])
            popInto(chain[chain.size() - 2]);
        if (chain.back() != l) {     // l lies strictly above the last vertex: insert it
            popInto(l);
            chain.push_back(l);
        }
        chain.push_back(keys[i]);
    }
    while (chain.size() >= 2) popInto(chain[chain.size() - 2]);
    return chain[0];
}
