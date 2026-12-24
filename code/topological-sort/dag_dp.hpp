#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Schedule {
    vector<long long> finish;   // earliest finishing time of each task
    vector<int> critical;       // a chain of tasks that takes the whole project time
};

// order must be a topological order of all vertices. An edge u -> v means that v
// cannot start before u has finished. Any number of tasks may run at once.
Schedule earliestFinish(const vector<vector<int>>& adj, const vector<int>& order,
                        const vector<long long>& duration) {
    int n = adj.size(), last = -1;
    vector<long long> start(n, 0), finish(n);
    vector<int> cause(n, -1);   // the prerequisite that v had to wait for the longest
    for (int u : order) {
        finish[u] = start[u] + duration[u];  // all edges into u were handled before
        if (last == -1 || finish[u] > finish[last]) last = u;
        for (int v : adj[u])
            if (cause[v] == -1 || finish[u] > start[v]) {
                start[v] = finish[u];
                cause[v] = u;
            }
    }
    vector<int> critical;
    for (int v = last; v != -1; v = cause[v]) critical.push_back(v);
    reverse(critical.begin(), critical.end());
    return {finish, critical};
}

// Number of different paths from s to every vertex, modulo mod.
vector<long long> countPaths(const vector<vector<int>>& adj, const vector<int>& order,
                             int s, long long mod) {
    vector<long long> ways(adj.size(), 0);
    ways[s] = 1 % mod;          // the path that stays at s
    for (int u : order)
        for (int v : adj[u]) ways[v] = (ways[v] + ways[u]) % mod;
    return ways;
}
