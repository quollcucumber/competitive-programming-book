#pragma once
#include <bits/stdc++.h>
using namespace std;

// dist[i][j] >= 0 is the cost of going from i to j. Start at place 0 and visit all the
// others once, in any order, without returning. Both functions give the smallest cost.
long long shortestTourPlain(const vector<vector<long long>>& dist) {  // O(n!)
    vector<int> order(dist.size());
    iota(order.begin(), order.end(), 0);  // must start sorted
    long long best = LLONG_MAX;
    do {
        long long cost = 0;
        for (size_t i = 1; i < order.size(); i++) cost += dist[order[i - 1]][order[i]];
        best = min(best, cost);
    } while (next_permutation(order.begin() + 1, order.end()));
    return best;
}

struct TourSearch {
    const vector<vector<long long>>& dist;
    vector<bool> visited;
    long long best = LLONG_MAX;

    explicit TourSearch(const vector<vector<long long>>& d) : dist(d), visited(d.size()) {}

    // We stand at place `at`, have visited `count` places and paid `cost`.
    void go(int at, int count, long long cost) {
        if (cost >= best) return;  // cannot become better than the best tour so far
        if (count == (int)dist.size()) { best = cost; return; }
        for (int next = 0; next < (int)dist.size(); next++) {
            if (visited[next]) continue;
            visited[next] = true;
            go(next, count + 1, cost + dist[at][next]);
            visited[next] = false;  // undo before the next choice
        }
    }
};

long long shortestTourPruned(const vector<vector<long long>>& dist) {
    TourSearch search(dist);
    search.visited[0] = true;
    search.go(0, 1, 0);
    return search.best;
}
