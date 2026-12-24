#pragma once
#include <bits/stdc++.h>
using namespace std;

// Follows x0, f(x0), f(f(x0)), ... using O(1) memory.
// Returns {tail, cycle}: the number of steps before the cycle, and its length.
template <class T, class F>
pair<long long, long long> findCycle(T x0, F f) {
    T slow = f(x0), fast = f(slow);
    while (slow != fast) {
        slow = f(slow);
        fast = f(f(fast));
    }
    long long tail = 0, cycle = 1;
    slow = x0;                          // fast stays at the meeting point
    while (slow != fast) {
        slow = f(slow);
        fast = f(fast);
        tail++;
    }
    for (fast = f(slow); fast != slow; fast = f(fast)) cycle++;
    return {tail, cycle};
}
