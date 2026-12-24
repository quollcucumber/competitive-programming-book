#pragma once
#include <bits/stdc++.h>
using namespace std;

struct DirectedMST {
    struct Edge { int from, to; long long w; };
    // A leftist heap per vertex. Heap node i is edge i, and -1 is the empty heap.
    struct Node { int left = -1, right = -1, rank = 1; long long key, add = 0; };
    int n;
    vector<Edge> edges;
    vector<Node> heap;

    DirectedMST(int n) : n(n) {}
    void addEdge(int u, int v, long long w) {
        edges.push_back({u, v, w});
        Node x;
        x.key = w;
        heap.push_back(x);
    }
    void apply(int h, long long d) { if (h != -1) heap[h].key += d, heap[h].add += d; }
    void pushDown(int h) {
        apply(heap[h].left, heap[h].add);
        apply(heap[h].right, heap[h].add);
        heap[h].add = 0;
    }
    int rankOf(int h) { return h == -1 ? 0 : heap[h].rank; }
    int merge(int a, int b) {
        if (a == -1 || b == -1) return a == -1 ? b : a;
        if (heap[b].key < heap[a].key) swap(a, b);
        pushDown(a);
        heap[a].right = merge(heap[a].right, b);
        if (rankOf(heap[a].left) < rankOf(heap[a].right)) swap(heap[a].left, heap[a].right);
        heap[a].rank = rankOf(heap[a].right) + 1;
        return a;
    }
    int pop(int h) { pushDown(h); return merge(heap[h].left, heap[h].right); }

    // Returns {weight, in}: in[v] is the index of the chosen edge into v (-1 at the root).
    // nullopt if some vertex cannot be reached. Call it once.
    optional<pair<long long, vector<int>>> solve(int root) {
        enum { FRESH, ON_PATH, DONE };
        int total = n;                              // nodes used, at most 2n - 1
        vector<int> top(2 * n, -1), in(2 * n, -1), up(2 * n, -1), rep(2 * n), state(2 * n);
        iota(rep.begin(), rep.end(), 0);
        auto find = [&](int v) {
            while (rep[v] != v) v = rep[v] = rep[rep[v]];
            return v;
        };
        for (int i = 0; i < (int)edges.size(); i++)
            top[edges[i].to] = merge(top[edges[i].to], i);
        state[root] = DONE;
        long long cost = 0;
        for (int s = 0; s < n; s++) {
            vector<int> path;
            int v = find(s);
            while (state[v] != DONE) {
                state[v] = ON_PATH;
                path.push_back(v);
                while (top[v] != -1 && find(edges[top[v]].from) == v) top[v] = pop(top[v]);
                if (top[v] == -1) return nullopt;
                in[v] = top[v];
                long long w = heap[top[v]].key;
                cost += w;
                apply(top[v], -w);                  // switching away from it costs the rest
                int u = find(edges[in[v]].from);
                if (state[u] == ON_PATH) {          // contract the cycle into a new node
                    int c = total++, x;
                    do {
                        x = path.back();
                        path.pop_back();
                        up[x] = rep[x] = c;
                        top[c] = merge(top[c], top[x]);
                    } while (x != u);
                    u = c;
                }
                v = u;
            }
            for (int x : path) state[x] = DONE;
        }
        vector<char> fixed(2 * n, 0);               // expand, newest node first
        for (int c = total - 1; c >= n; c--) if (!fixed[c] && in[c] != -1)
            for (int x = edges[in[c]].to; x != c; x = up[x]) in[x] = in[c], fixed[x] = 1;
        in.resize(n);
        return make_pair(cost, in);
    }
};
