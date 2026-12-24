#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Job {
    int deadline;
    long long reward;
};

// Earlier deadline first. For equal deadlines, larger reward first.
// Returns positions into jobs. Jobs that tie completely stay in input order.
vector<int> jobOrder(const vector<Job>& jobs) {
    vector<int> order(jobs.size());
    iota(order.begin(), order.end(), 0);  // 0, 1, 2, ...
    stable_sort(order.begin(), order.end(), [&](int i, int j) {
        const Job &a = jobs[i], &b = jobs[j];
        if (a.deadline != b.deadline) return a.deadline < b.deadline;
        return a.reward > b.reward;
    });
    return order;
}

// Repeatedly merges the two smallest piles and returns the sum of all merged sizes.
// The answer must fit into a long long.
long long mergeCost(const vector<long long>& piles) {
    priority_queue<long long, vector<long long>, greater<long long>> smallest(
        piles.begin(), piles.end());
    long long cost = 0;
    while (smallest.size() > 1) {
        long long x = smallest.top(); smallest.pop();
        long long y = smallest.top(); smallest.pop();
        cost += x + y;
        smallest.push(x + y);
    }
    return cost;
}
