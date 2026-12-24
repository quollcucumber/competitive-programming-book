#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Job { long long length, due, weight; };  // each day late costs weight

// An order of at most 64 jobs with a small total cost; the order is exact if `width` is
// large enough to keep every state.
pair<long long, vector<int>> beamSchedule(const vector<Job>& jobs, int width) {
    int n = jobs.size();
    struct State { long long cost, time; unsigned long long done; int parent, last; };
    vector<vector<State>> layer(n + 1);  // layer[d]: states with d jobs done
    layer[0].push_back({0, 0, 0, -1, -1});
    for (int d = 0; d < n; d++) {
        unordered_map<unsigned long long, State> next;  // the best state for each set
        for (int i = 0; i < (int)layer[d].size(); i++) {
            const State& s = layer[d][i];
            for (int j = 0; j < n; j++) {
                if (s.done >> j & 1) continue;
                long long time = s.time + jobs[j].length;
                long long cost = s.cost + max(0LL, time - jobs[j].due) * jobs[j].weight;
                auto done = s.done | 1ULL << j;
                auto it = next.find(done);
                if (it == next.end() || cost < it->second.cost)
                    next[done] = {cost, time, done, i, j};
            }
        }
        auto& to = layer[d + 1];
        for (auto& [set, s] : next) to.push_back(s);
        auto better = [](const State& a, const State& b) { return a.cost < b.cost; };
        if ((int)to.size() > width) {
            nth_element(to.begin(), to.begin() + width, to.end(), better);
            to.resize(width);
        }
    }
    const auto& end = layer[n];
    int at = min_element(end.begin(), end.end(), [](const State& a, const State& b) {
                 return a.cost < b.cost; }) - end.begin();
    long long cost = end[at].cost;
    vector<int> order(n);
    for (int d = n; d > 0; d--) order[d - 1] = layer[d][at].last, at = layer[d][at].parent;
    return {cost, order};
}
