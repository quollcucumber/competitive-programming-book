#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mst/kruskal.hpp"

// Same result as kruskal (up to ties), as edge indices in no special order.
vector<int> boruvka(int n, const vector<Edge>& edges) {
    Groups groups(n);
    vector<int> chosen;
    while (true) {
        vector<int> best(n, -1);  // best[g] = lightest edge leaving group g
        for (int i = 0; i < (int)edges.size(); i++) {
            int a = groups.find(edges[i].u), b = groups.find(edges[i].v);
            if (a == b) continue;
            for (int g : {a, b})  // strict <, so the smaller index wins a tie
                if (best[g] == -1 || edges[i].w < edges[best[g]].w) best[g] = i;
        }
        bool merged = false;
        for (int i : best)  // two groups may have picked the same edge
            if (i != -1 && groups.unite(edges[i].u, edges[i].v)) {
                chosen.push_back(i);
                merged = true;
            }
        if (!merged) return chosen;
    }
}
