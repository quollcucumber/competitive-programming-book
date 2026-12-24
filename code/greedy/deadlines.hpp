#pragma once
#include <bits/stdc++.h>
using namespace std;

// jobs[i] = (deadline, profit), profit >= 0, deadline >= 1. Every job takes one unit.
// Largest total profit of jobs that can all be finished by their deadlines.
long long bestProfit(vector<pair<int, long long>> jobs) {
    sort(jobs.begin(), jobs.end());
    priority_queue<long long, vector<long long>, greater<>> kept;  // smallest on top
    long long total = 0;
    for (auto [deadline, profit] : jobs) {
        kept.push(profit);
        total += profit;
        if ((int)kept.size() > deadline) {  // one job too many: regret the cheapest
            total -= kept.top();
            kept.pop();
        }
    }
    return total;
}
