#pragma once
#include <bits/stdc++.h>
using namespace std;

// Calls answer(v) once per vertex, at a moment when exactly the vertices of its subtree
// have been added. Needs add(v), remove(v), answer(v). O(n log n) calls of add and remove.
template <class Add, class Remove, class Answer>
struct Sack {
    const vector<vector<int>>& adj;
    Add add; Remove remove; Answer answer;
    vector<int> in, out, heavy, vertexAt;  // subtree of v = positions in[v] .. out[v]-1
    Sack(const vector<vector<int>>& g, int root, Add a, Remove r, Answer q)
        : adj(g), add(a), remove(r), answer(q), in(g.size()), out(g.size()),
          heavy(g.size(), -1) {
        prepare(root, -1);
        run(root, -1, true);
    }
    void prepare(int v, int parent) {
        in[v] = vertexAt.size();
        vertexAt.push_back(v);
        int largest = 0;
        for (int c : adj[v]) if (c != parent) {
            prepare(c, v);
            if (out[c] - in[c] > largest) largest = out[c] - in[c], heavy[v] = c;
        }
        out[v] = vertexAt.size();
    }
    void run(int v, int parent, bool keep) {
        for (int c : adj[v]) if (c != parent && c != heavy[v]) run(c, v, false);
        if (heavy[v] != -1) run(heavy[v], v, true);     // its vertices stay added
        add(v);
        for (int c : adj[v]) if (c != parent && c != heavy[v])
            for (int i = in[c]; i < out[c]; i++) add(vertexAt[i]);
        answer(v);
        if (!keep) for (int i = in[v]; i < out[v]; i++) remove(vertexAt[i]);
    }
};
