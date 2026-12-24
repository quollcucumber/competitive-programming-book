#pragma once
#include <bits/stdc++.h>
using namespace std;

mt19937_64 rng(1);  // the same seed gives the same tests every time

long long randomInt(long long low, long long high) {  // both ends included
    return uniform_int_distribution<long long>(low, high)(rng);
}

vector<int> randomArray(int n, int low, int high) {
    vector<int> a(n);
    for (int& x : a) x = (int)randomInt(low, high);
    return a;
}

vector<int> randomPermutation(int n) {  // the numbers 0..n-1 in random order
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    shuffle(p.begin(), p.end(), rng);
    return p;
}

// Edges of a tree on vertices 0..n-1. Each vertex is attached to one of the `reach`
// vertices before it: reach = 1 gives a path, reach = n a bushy tree.
vector<pair<int, int>> randomTree(int n, int reach) {
    vector<int> name = randomPermutation(n);
    vector<pair<int, int>> edges;
    for (int v = 1; v < n; v++) {
        int parent = (int)randomInt(max(0, v - reach), v - 1);
        edges.push_back({name[v], name[parent]});
        if (randomInt(0, 1)) swap(edges.back().first, edges.back().second);
    }
    shuffle(edges.begin(), edges.end(), rng);
    return edges;
}
