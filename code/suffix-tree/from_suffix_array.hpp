#pragma once
#include <bits/stdc++.h>
using namespace std;

// Shape of the suffix tree from sa and lcp (lcp[k] belongs to sa[k-1], sa[k]).
// Node 0 is the root. A suffix that is a prefix of another one gets no leaf of its own
// unless the string was given a unique last letter.
struct TreeFromArray {
    vector<int> parent, depth, leafOf;               // leafOf[i] = node of suffix i
    TreeFromArray(const vector<int>& sa, const vector<int>& lcp)
        : parent{-1}, depth{0}, leafOf(sa.size()) {
        int n = sa.size();
        vector<int> path = {0};                      // root to the last leaf added
        auto add = [&](int par, int dep) {
            parent.push_back(par);
            depth.push_back(dep);
            return (int)parent.size() - 1;
        };
        for (int k = 0; k < n; k++) {
            int h = lcp[k], cut = -1;
            while (depth[path.back()] > h) cut = path.back(), path.pop_back();
            if (depth[path.back()] < h) {            // split the edge above cut
                int mid = add(path.back(), h);
                parent[cut] = mid;
                path.push_back(mid);
            }
            path.push_back(leafOf[sa[k]] = add(path.back(), n - sa[k]));
        }
    }
};
