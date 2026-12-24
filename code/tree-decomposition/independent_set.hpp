#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "tree-decomposition/nice.hpp"

// Largest total weight of a set of vertices with no edge inside. O(n w 2^w).
long long maxIndependentSet(const vector<set<int>>& adj, const vector<long long>& weight) {
    const long long NEG = LLONG_MIN / 4;          // marks impossible states
    struct State {
        vector<int> bag;                          // sorted; bit i of a mask is bag[i]
        vector<long long> f;                      // f[mask]: best weight below this node
    };
    vector<State> st;
    for (auto [kind, v] : makeNice(eliminate(adj))) {
        if (kind == NiceStep::LEAF) { st.push_back({{}, {0}}); continue; }
        State& s = st.back();
        if (kind == NiceStep::JOIN) {
            State& t = st[st.size() - 2];         // the same bag as s
            for (int m = 0; m < (int)t.f.size(); m++) {
                long long counted = 0;            // these vertices are in both halves
                for (int i = 0; i < (int)t.bag.size(); i++)
                    if (m >> i & 1) counted += weight[t.bag[i]];
                t.f[m] = t.f[m] <= NEG / 2 ? NEG : t.f[m] + s.f[m] - counted;
            }
            st.pop_back();
            continue;
        }
        int p = lower_bound(s.bag.begin(), s.bag.end(), v) - s.bag.begin();
        int low = (1 << p) - 1;
        if (kind == NiceStep::INTRODUCE) {
            int bad = 0;                          // neighbours of v in the bag
            for (int i = 0; i < (int)s.bag.size(); i++)
                if (adj[v].count(s.bag[i])) bad |= 1 << i;
            vector<long long> g(2 * s.f.size());
            for (int m = 0; m < (int)s.f.size(); m++) {
                int wide = (m & low) | (m & ~low) << 1;      // make room for bit p
                g[wide] = s.f[m];
                bool no = (m & bad) || s.f[m] <= NEG / 2;
                g[wide | 1 << p] = no ? NEG : s.f[m] + weight[v];
            }
            s.f = g;
            s.bag.insert(s.bag.begin() + p, v);
        } else {
            vector<long long> g(s.f.size() / 2);
            for (int m = 0; m < (int)g.size(); m++) {
                int wide = (m & low) | (m & ~low) << 1;
                g[m] = max(s.f[wide], s.f[wide | 1 << p]);   // v out, or v in
            }
            s.f = g;
            s.bag.erase(s.bag.begin() + p);
        }
    }
    return st[0].f[0];
}
