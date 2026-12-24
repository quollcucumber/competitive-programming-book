#pragma once
#include <bits/stdc++.h>
using namespace std;

struct TreeDecomposition {
    vector<vector<int>> bag;     // sorted; the bag made when some vertex was removed
    vector<int> parent;          // parent[i] > i, or -1 for the last bag of a component
    int width() const {
        size_t biggest = 1;
        for (auto& b : bag) biggest = max(biggest, b.size());
        return (int)biggest - 1;
    }
};

// adj[v]: set of neighbours, no loops. Always removes a vertex of smallest degree.
// If the treewidth is at most 2, the result has the smallest possible width.
TreeDecomposition eliminate(vector<set<int>> adj) {
    int n = adj.size();
    TreeDecomposition td;
    td.bag.resize(n), td.parent.assign(n, -1);
    vector<int> when(n, -1);                    // when[v]: index of the bag that removed v
    set<pair<int, int>> byDegree;
    for (int v = 0; v < n; v++) byDegree.insert({(int)adj[v].size(), v});
    for (int i = 0; i < n; i++) {
        int v = byDegree.begin()->second;
        byDegree.erase(byDegree.begin());
        when[v] = i;
        vector<int> nb(adj[v].begin(), adj[v].end());
        td.bag[i] = nb;
        td.bag[i].insert(upper_bound(td.bag[i].begin(), td.bag[i].end(), v), v);
        for (int x : nb) byDegree.erase({(int)adj[x].size(), x});
        for (int x : nb) {                        // the neighbours become a clique
            adj[x].erase(v);
            for (int y : nb) if (x != y) adj[x].insert(y);
        }
        for (int x : nb) byDegree.insert({(int)adj[x].size(), x});
    }
    for (int i = 0; i < n; i++)
        for (int x : td.bag[i])
            if (when[x] > i && (td.parent[i] == -1 || when[x] < td.parent[i]))
                td.parent[i] = when[x];           // the first neighbour to be removed later
    return td;
}
