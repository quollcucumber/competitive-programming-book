#pragma once
#include <bits/stdc++.h>
using namespace std;

// Calls makeTest(size) for growing sizes until the two solutions disagree. Returns the
// failing input, or nothing if all rounds agree.
template <class MakeTest, class Fast, class Brute>
auto findFailure(MakeTest makeTest, Fast fast, Brute brute, int maxSize, int rounds)
    -> optional<decltype(makeTest(1))> {
    for (int size = 1; size <= maxSize; size++)
        for (int round = 0; round < rounds; round++) {
            auto input = makeTest(size);
            if (fast(input) != brute(input)) return input;
        }
    return nullopt;
}
