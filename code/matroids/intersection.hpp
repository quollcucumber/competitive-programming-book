#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest set of elements 0..size-1 that is independent in both matroids.
template <class M1, class M2>
vector<int> matroidIntersection(int size, M1& m1, M2& m2) {
    vector<char> in(size, 0);
    while (true) {
        vector<int> I;
        for (int x = 0; x < size; x++) if (in[x]) I.push_back(x);
        vector<vector<int>> adj(size);
        vector<char> sink(size, 0);
        vector<int> from(size, -2), q;               // -2: not reached, -1: a source

        m1.clear(); m2.clear();
        for (int y : I) m1.add(y), m2.add(y);
        for (int x = 0; x < size; x++) if (!in[x]) {
            if (m1.canAdd(x)) from[x] = -1, q.push_back(x);
            sink[x] = m2.canAdd(x);
        }
        for (int y : I) {                            // which x can replace y?
            m1.clear(); m2.clear();
            for (int z : I) if (z != y) m1.add(z), m2.add(z);
            for (int x = 0; x < size; x++) if (!in[x]) {
                if (m1.canAdd(x)) adj[y].push_back(x);
                if (m2.canAdd(x)) adj[x].push_back(y);
            }
        }
        int end = -1;
        for (int i = 0; i < (int)q.size() && end == -1; i++) {   // BFS: shortest path
            int u = q[i];
            if (sink[u]) { end = u; break; }
            for (int v : adj[u]) if (from[v] == -2) from[v] = u, q.push_back(v);
        }
        if (end == -1) return I;
        for (int u = end; u != -1; u = from[u]) in[u] ^= 1;      // flip along the path
    }
}
