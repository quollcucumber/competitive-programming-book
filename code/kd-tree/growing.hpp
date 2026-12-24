#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "kd-tree/kd_tree.hpp"

// A growing set of sites. tree[k] is empty or holds exactly 2^k sites.
struct GrowingKdTree {
    vector<KdTree> tree;

    void insert(Site s) {
        vector<Site> all{s};
        size_t k = 0;
        for (; k < tree.size() && !tree[k].p.empty(); k++) {
            all.insert(all.end(), tree[k].p.begin(), tree[k].p.end());
            tree[k] = KdTree();
        }
        if (k == tree.size()) tree.emplace_back();
        tree[k] = KdTree(all);
    }
    Nearest nearest(ll x, ll y) const {         // id is -1 if there are no sites
        Nearest best;
        for (auto& t : tree) t.nearest(0, t.p.size(), x, y, best);
        return best;
    }
    int count(const Box& q) const {
        int sum = 0;
        for (auto& t : tree) sum += t.count(0, t.p.size(), q);
        return sum;
    }
};
