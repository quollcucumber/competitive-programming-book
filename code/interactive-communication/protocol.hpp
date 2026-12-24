#pragma once
#include <bits/stdc++.h>
using namespace std;

// ask(x) must return true exactly when secret >= x. The secret is in [lo, hi].
// Uses at most ceil(log2(hi - lo + 1)) questions.
template <class Ask>
long long findSecret(long long lo, long long hi, Ask ask) {
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;    // lo < mid <= hi
        if (ask(mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// The version of ask that talks to a real judge.
bool askJudge(long long x) {
    cout << "? " << x << endl;                      // endl flushes
    int reply;
    if (!(cin >> reply) || reply == -1) exit(0);    // the judge has given up on us
    return reply == 1;
}
