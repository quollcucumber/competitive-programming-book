#pragma once
#include <bits/stdc++.h>
using namespace std;

// Trees on vertices 0..n-1 with n >= 2; a code has n-2 entries in 0..n-1. Both are O(n).
vector<int> treeToCode(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> parent(n, -1), degree(n), order = {n - 1};  // root at n-1: never removed
    for (int i = 0; i < (int)order.size(); i++) {
        int v = order[i];
        degree[v] = adj[v].size();
        for (int to : adj[v])
            if (to != parent[v]) parent[to] = v, order.push_back(to);
    }
    vector<int> code;
    int scan = 0;
    while (degree[scan] != 1) scan++;
    for (int leaf = scan; (int)code.size() < n - 2;) {
        int p = parent[leaf];
        code.push_back(p);
        if (--degree[p] == 1 && p < scan) {
            leaf = p;  // a new leaf that is smaller than everything still ahead
        } else {
            do scan++; while (degree[scan] != 1);
            leaf = scan;
        }
    }
    return code;
}

vector<pair<int, int>> codeToTree(const vector<int>& code) {
    int n = code.size() + 2;
    vector<int> degree(n, 1);
    for (int v : code) degree[v]++;
    vector<pair<int, int>> edges;
    int scan = 0;
    while (degree[scan] != 1) scan++;
    int leaf = scan;
    for (int p : code) {
        edges.push_back({leaf, p});
        if (--degree[p] == 1 && p < scan) {
            leaf = p;
        } else {
            do scan++; while (degree[scan] != 1);
            leaf = scan;
        }
    }
    edges.push_back({leaf, n - 1});
    return edges;
}
