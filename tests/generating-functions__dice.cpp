#include "generating-functions/dice.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
int main() {
    Binomials C(2000100);
    for (int k = 1; k <= 7; k++) for (int m = 1; m <= 7; m++) {
        vector<ll> ways = {1};
        for (int i = 0; i < k; i++) {
            vector<ll> next(ways.size() + m - 1);
            for (size_t s = 0; s < ways.size(); s++) for (int v = 0; v < m; v++) next[s + v] += ways[s];
            ways = next;
        }
        for (int n = 0; n < (int)ways.size() + 5; n++)
            CHECK(boundedSums(k, m, n, C) == (n < (int)ways.size() ? ways[n] : 0));
    }
    int k = 1000000;                             // coins: 0 or 1 each, so C(k, n)
    for (int n : {0, 1, 500000, 1000000}) CHECK(boundedSums(k, 2, n, C) == C.choose(k, n));
}
