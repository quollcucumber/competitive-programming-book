#pragma once
#include <bits/stdc++.h>
using namespace std;

// jobs[i] = (deadline, duration), all start at time 0 on one machine.
// Smallest possible value of the largest lateness max(0, finish - deadline).
long long minMaxLateness(vector<pair<long long, long long>> jobs) {
    sort(jobs.begin(), jobs.end());  // earliest deadline first
    long long clock = 0, worst = 0;
    for (auto [deadline, duration] : jobs) {
        clock += duration;
        worst = max(worst, clock - deadline);
    }
    return worst;
}
