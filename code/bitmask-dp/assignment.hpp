#pragma once
#include <bits/stdc++.h>
using namespace std;

// Person i gets one job, all different; cost[i][j] is the price of job j for person i.
// Needs at least as many jobs as people. Returns the smallest total price.
long long cheapestAssignment(const vector<vector<int>>& cost) {
    int people = cost.size();
    if (people == 0) return 0;
    int jobs = cost[0].size();
    vector<long long> best(1 << jobs, LLONG_MAX);
    best[0] = 0;
    long long answer = LLONG_MAX;
    for (int S = 0; S < 1 << jobs; S++) {  // S = jobs already given away
        int i = __builtin_popcount(S);     // people 0..i-1 have them; i is next
        if (i > people) continue;
        if (i == people) { answer = min(answer, best[S]); continue; }
        for (int j = 0; j < jobs; j++)
            if (!(S >> j & 1))
                best[S | 1 << j] = min(best[S | 1 << j], best[S] + cost[i][j]);
    }
    return answer;
}
