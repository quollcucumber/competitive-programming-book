#pragma once
#include <bits/stdc++.h>
using namespace std;

// Every lists[i] is sorted in increasing order. Returns all elements in sorted order.
vector<int> mergeSorted(const vector<vector<int>>& lists) {
    // (value, which list, position in that list): the first unused element of each list
    typedef tuple<int, int, int> Item;
    priority_queue<Item, vector<Item>, greater<Item>> pq;
    for (int i = 0; i < (int)lists.size(); i++)
        if (!lists[i].empty()) pq.push({lists[i][0], i, 0});
    vector<int> out;
    while (!pq.empty()) {
        auto [value, i, pos] = pq.top();
        pq.pop();
        out.push_back(value);
        if (pos + 1 < (int)lists[i].size()) pq.push({lists[i][pos + 1], i, pos + 1});
    }
    return out;
}
