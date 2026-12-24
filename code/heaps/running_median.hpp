#pragma once
#include <bits/stdc++.h>
using namespace std;

// After m insertions, median() is the element of rank ceil(m/2) in sorted order,
// counting ranks from 1. For even m this is the lower of the two middle elements.
struct RunningMedian {
    priority_queue<int> low;                              // smaller half, largest on top
    priority_queue<int, vector<int>, greater<int>> high;  // larger half, smallest on top

    void insert(int x) {
        if (low.empty() || x <= low.top()) low.push(x);
        else high.push(x);
        // restore: low.size() is high.size() or high.size() + 1
        if (low.size() > high.size() + 1) {
            high.push(low.top());
            low.pop();
        } else if (low.size() < high.size()) {
            low.push(high.top());
            high.pop();
        }
    }
    int median() const { return low.top(); }  // needs at least one insertion
};
