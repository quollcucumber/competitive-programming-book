#pragma once
#include <bits/stdc++.h>
using namespace std;

// result[v] = merge of lift(value of branch, w, v) over all neighbours w of v.
// merge must be associative and commutative with neutral element id.
// lift(x, w, v): x is the merge over all neighbours of w except v; returns what v receives.
template <class T, class Merge, class Lift>
vector<T> reroot(const vector<vector<int>>& adj, T id, Merge merge, Lift lift) {
    int n = adj.size();
    vector<int> parent(n, -1), order{0};
    for (int i = 0; i < n; i++)
        for (int w : adj[order[i]]) if (w != parent[order[i]]) {
            parent[w] = order[i];
            order.push_back(w);
        }
    vector<T> below(n, id), above(n, id), result(n, id);
    for (int i = n - 1; i > 0; i--) {
        int v = order[i], p = parent[v];
        below[p] = merge(below[p], lift(below[v], v, p));
    }
    for (int v : order) {            // above[v] = what v receives from its parent
        int d = adj[v].size();
        vector<T> suffix(d + 1, id);
        auto received = [&](int i) {
            int w = adj[v][i];
            return w == parent[v] ? above[v] : lift(below[w], w, v);
        };
        for (int i = d - 1; i >= 0; i--) suffix[i] = merge(received(i), suffix[i + 1]);
        result[v] = suffix[0];
        T prefix = id;               // merge over neighbours 0..i-1
        for (int i = 0; i < d; i++) {
            int w = adj[v][i];
            if (w != parent[v]) above[w] = lift(merge(prefix, suffix[i + 1]), v, w);
            prefix = merge(prefix, received(i));
        }
    }
    return result;
}
