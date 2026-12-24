#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max_fenwick.hpp"

// Two workers stand at p and q on a line. Jobs x[0], x[1], ... are done in this order,
// each by a worker who walks to it. Smallest total walking distance. O(n log n).
long long twoWorkers(long long p, long long q, const vector<long long>& x) {
    vector<long long> at = x;
    at.push_back(p), at.push_back(q);
    sort(at.begin(), at.end());
    at.erase(unique(at.begin(), at.end()), at.end());
    int m = at.size();
    auto rankOf = [&](long long v) {
        return int(lower_bound(at.begin(), at.end(), v) - at.begin());
    };
    // d[y] = best cost with one worker at the last job and the idle one at y.
    // The true d[y] is the stored value plus `shift`. Both trees hold negated values.
    MaxFenwick left(m), right(m);         // left: -(d[y] - y), right: -(d[y] + y), mirrored
    long long shift = 0, last = p, answer = 0;
    auto store = [&](long long y, long long d) {
        int r = rankOf(y);
        left.raise(r, y - d);
        right.raise(m - 1 - r, -y - d);
    };
    store(q, 0);
    for (long long to : x) {
        int r = rankOf(to);
        long long idleMoves = min(to - left.best(r + 1), -to - right.best(m - r));
        long long step = abs(to - last);
        answer = min(answer + step, idleMoves + shift);
        shift += step;                    // the same worker goes: every d[y] grows by step
        store(last, idleMoves - step);    // the idle one goes: `last` is where one stays
        last = to;
    }
    return answer;
}
