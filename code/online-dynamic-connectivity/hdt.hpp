#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "online-dynamic-connectivity/euler_forest.hpp"

struct DynamicConnectivity {
    struct Edge { int u, v, level; bool tree; vector<pair<int, int>> arcs; int pos[2]; };
    int n, components;
    EulerForest f;
    vector<vector<int>> nodeOf;         // nodeOf[i][v]: node of v in F_i, made on demand
    unordered_map<int, vector<int>> extra;  // vertex node -> its non-tree edges
    vector<Edge> edges;

    DynamicConnectivity(int n) : n(n), components(n),
        nodeOf(__lg(max(n, 1)) + 2, vector<int>(n, 0)) {}

    int node(int i, int v) {
        int& x = nodeOf[i][v];
        if (!x) x = f.newNode(v, true);
        return x;
    }
    bool connected(int u, int v) { return f.connected(node(0, u), node(0, v)); }
    int componentSize(int v) { return f.sizeOf(node(0, v)); }

    int insert(int u, int v) {          // returns the id needed by erase
        int id = edges.size();
        edges.push_back({u, v, 0, false, {}, {0, 0}});
        if (connected(u, v)) addExtra(id);
        else {
            components--;
            edges[id].tree = true;
            linkAt(0, id);
            f.mark(edges[id].arcs[0].first, f.TREE, true);
        }
        return id;
    }
    void erase(int id) {
        if (!edges[id].tree) { removeExtra(id); return; }
        for (auto [a, b] : edges[id].arcs) f.cut(a, b);
        components++;
        for (int i = edges[id].level; i >= 0; i--)
            if (replace(i, edges[id].u, edges[id].v)) { components--; return; }
    }
private:
    void linkAt(int i, int id) {        // put tree edge id into F_i
        Edge& e = edges[id];
        int a = f.newNode(id, false), b = f.newNode(id, false);
        f.link(node(i, e.u), node(i, e.v), a, b);
        e.arcs.push_back({a, b});       // so arcs[i] belongs to F_i
    }
    void addExtra(int id) {
        Edge& e = edges[id];
        for (int k : {0, 1}) {
            int x = node(e.level, k ? e.v : e.u);
            auto& list = extra[x];
            e.pos[k] = list.size();
            list.push_back(2 * id + k);
            if (list.size() == 1) f.mark(x, f.EXTRA, true);
        }
    }
    void removeExtra(int id) {
        Edge& e = edges[id];
        for (int k : {0, 1}) {
            int x = node(e.level, k ? e.v : e.u);
            auto& list = extra[x];
            int last = list.back();     // move the last entry into the gap
            list[e.pos[k]] = last;
            edges[last / 2].pos[last % 2] = e.pos[k];
            list.pop_back();
            if (list.empty()) f.mark(x, f.EXTRA, false);
        }
    }
    bool replace(int i, int u, int v) {
        int a = node(i, u), b = node(i, v);
        if (f.sizeOf(a) > f.sizeOf(b)) swap(a, b);  // a is in the smaller part
        while (int x = f.findMarked(a, f.TREE)) {   // 1. lift tree edges of level i
            int id = f.t[x].id;
            f.mark(x, f.TREE, false);
            edges[id].level++;
            linkAt(i + 1, id);
            f.mark(edges[id].arcs[i + 1].first, f.TREE, true);
        }
        while (int x = f.findMarked(a, f.EXTRA)) {  // 2. try non-tree edges
            int id = extra[x].back() / 2;
            Edge& e = edges[id];
            removeExtra(id);
            if (f.connected(node(i, e.u), node(i, e.v))) {
                e.level++;                          // both ends in the smaller part
                addExtra(id);
            } else {
                e.tree = true;
                for (int j = 0; j <= i; j++) linkAt(j, id);
                f.mark(e.arcs[i].first, f.TREE, true);
                return true;
            }
        }
        return false;
    }
};
