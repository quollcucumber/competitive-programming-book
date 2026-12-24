#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Task { long long time, weight; };  // both at least 1

// Smallest possible sum of weight * finishing time over all orders.
// Products must fit in long long.
long long minWeightedFinish(vector<Task> tasks) {
    sort(tasks.begin(), tasks.end(), [](const Task& x, const Task& y) {
        return x.time * y.weight < y.time * x.weight;  // x.time/x.weight is smaller
    });
    long long clock = 0, total = 0;
    for (const Task& t : tasks) {
        clock += t.time;
        total += t.weight * clock;
    }
    return total;
}
