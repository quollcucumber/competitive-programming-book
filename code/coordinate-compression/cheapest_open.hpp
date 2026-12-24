#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Offer { long long l, r, price; };       // valid at times l <= t < r

// For every asked time, the lowest price among the valid offers, or -1 if none.
vector<long long> cheapestAt(vector<Offer> offers, const vector<long long>& times) {
    sort(offers.begin(), offers.end(),
         [](const Offer& x, const Offer& y) { return x.l < y.l; });
    vector<int> order(times.size());           // visit the questions from left to right
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return times[i] < times[j]; });

    // (price, r) of the offers that have started; the cheapest is on top.
    using Entry = pair<long long, long long>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> started;
    vector<long long> answer(times.size(), -1);
    size_t next = 0;
    for (int q : order) {
        long long t = times[q];
        for (; next < offers.size() && offers[next].l <= t; next++)
            started.push({offers[next].price, offers[next].r});
        while (!started.empty() && started.top().second <= t) started.pop();  // expired
        if (!started.empty()) answer[q] = started.top().first;
    }
    return answer;
}
