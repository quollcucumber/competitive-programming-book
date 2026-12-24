#pragma once
#include <bits/stdc++.h>
using namespace std;

// Every vertex v gets a value x[v] in {0, 1}. Maximise the sum of single[v][x[v]] over
// vertices plus the sum of the edge tables. Works when the graph has treewidth <= 2.
struct EdgeTables {
    static constexpr long long NEG = -(1LL << 60);           // use this for "forbidden"
    using Table = array<array<long long, 2>, 2>;
    vector<array<long long, 2>> single;
    vector<map<int, Table>> table;             // table[u][v][x[u]][x[v]]

    EdgeTables(int n) : single(n, {0, 0}), table(n) {}
    static long long plus(long long a, long long b) { return max(NEG, a + b); }
    // Adds a table to the pair u, v. Parallel edges simply add up.
    void addEdge(int u, int v, Table t) {
        for (auto* e : {&table[u], &table[v]}) e->insert({e == &table[u] ? v : u, {}});
        for (int a : {0, 1}) for (int b : {0, 1}) {
            table[u][v][a][b] = plus(table[u][v][a][b], t[a][b]);
            table[v][u][b][a] = table[u][v][a][b];
        }
    }
    // Returns {false, 0} if the treewidth is more than 2. Destroys the tables.
    pair<bool, long long> solve() {
        int n = single.size(), removed = 0;
        long long total = 0;
        vector<int> q;
        vector<char> queued(n, 0);
        auto check = [&](int v) {
            if (!queued[v] && table[v].size() <= 2) queued[v] = 1, q.push_back(v);
        };
        for (int v = 0; v < n; v++) check(v);
        for (; removed < (int)q.size(); removed++) {
            int v = q[removed];
            vector<pair<int, Table>> e(table[v].begin(), table[v].end());
            for (auto& [x, t] : e) table[x].erase(v);
            if (e.empty()) {
                total = plus(total, max(single[v][0], single[v][1]));
            } else if (e.size() == 1) {                      // a hanging vertex
                auto& [x, t] = e[0];
                for (int b : {0, 1})
                    single[x][b] = plus(single[x][b], max(plus(single[v][0], t[0][b]),
                                                          plus(single[v][1], t[1][b])));
            } else {                                         // series, then parallel
                auto& [x, t] = e[0];
                auto& [y, u] = e[1];
                Table made;
                for (int b : {0, 1}) for (int c : {0, 1})
                    made[b][c] = max(plus(single[v][0], plus(t[0][b], u[0][c])),
                                     plus(single[v][1], plus(t[1][b], u[1][c])));
                addEdge(x, y, made);
            }
            for (auto& [x, t] : e) check(x);
        }
        return {removed == n, removed == n ? total : 0};
    }
};
