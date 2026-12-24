#include "bit-manipulation/single_bits.hpp"
#include "bit-manipulation/odd_one_out.hpp"
#include "bit-manipulation/team_split.hpp"
#include "bit-manipulation/fixed_size.hpp"
#include "bit-manipulation/gray_code.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

mt19937_64 rng(2);
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

// Splits people first..n-1 by putting each into an old team or a new one.
void splits(int n, int first, vector<int>& teams, const vector<long long>& value, long long& best) {
    if (first == n) {
        long long s = 0;
        for (int t : teams) s += value[t];
        best = max(best, s);
        return;
    }
    for (size_t i = 0; i < teams.size(); i++) {
        teams[i] |= 1 << first;
        splits(n, first + 1, teams, value, best);
        teams[i] ^= 1 << first;
    }
    teams.push_back(1 << first);
    splits(n, first + 1, teams, value, best);
    teams.pop_back();
}

int main() {
    for (int it = 0; it < 20000; it++) {
        long long x = (long long)(rng() >> 1) >> rng() % 63;
        if (it < 300) x = it;
        if (it == 300) x = LLONG_MAX;
        vector<int> digit, pos;
        for (long long y = x; y; y /= 2) digit.push_back(y % 2);
        digit.resize(63);
        for (int i = 0; i < 63; i++) if (digit[i]) pos.push_back(i);
        auto value = [&](vector<int> d) { long long v = 0; for (int i = 62; i >= 0; i--) v = 2 * v + d[i]; return v; };
        CHECK(value(digit) == x);
        for (int i = 0; i < 63; i++) {
            auto d = digit;
            CHECK(hasBit(x, i) == digit[i]);
            d[i] = 1; CHECK(setBit(x, i) == value(d));
            d[i] = 0; CHECK(clearBit(x, i) == value(d));
            d[i] = !digit[i]; CHECK(flipBit(x, i) == value(d));
        }
        CHECK(onePositions(x) == pos);
        CHECK(lowestOne(x) == (pos.empty() ? 0 : 1LL << pos[0]));
        CHECK(lowestOne(-x) == lowestOne(x));
        CHECK(isPowerOfTwo(x) == (pos.size() == 1));
    }
    CHECK(!isPowerOfTwo(-8) && !isPowerOfTwo(LLONG_MIN));

    for (int it = 0; it < 5000; it++) {
        int k = rng() % 6;
        int range = it % 2 ? 10 : INT_MAX;
        set<int> s;
        while ((int)s.size() <= k) s.insert(it % 9 == 0 && s.empty() ? INT_MAX : rng() % range);
        vector<int> v(s.begin(), s.end()), a;
        shuffle(v.begin(), v.end(), rng);
        for (int i = 0; i <= k; i++) for (int j = 0; j < (i ? 3 : 1); j++) a.push_back(v[i]);
        shuffle(a.begin(), a.end(), rng);
        CHECK(onceAmongTriples(a) == v[0]);
    }

    for (int it = 0; it < 3000; it++) {
        int n = it % 8;
        vector<long long> value(1 << n);
        for (auto& v : value) v = (long long)(rng() % 41) - (it % 3 ? 20 : 40);
        long long best = LLONG_MIN;
        vector<int> teams;
        splits(n, 0, teams, value, best);
        CHECK(bestSplit(n, value) == best);
    }

    for (int n = 1; n <= 14; n++) for (int k = 1; k <= n; k++) {
        vector<int> want;
        for (int m = 0; m < 1 << n; m++) if (__builtin_popcount(m) == k) want.push_back(m);
        CHECK(masksWithKOnes(n, k) == want);
    }
    CHECK(masksWithKOnes(30, 30) == vector<int>{(1 << 30) - 1});
    CHECK(masksWithKOnes(30, 1).size() == 30);

    for (unsigned i = 0; i < 1u << 20; i++) {
        CHECK(__builtin_popcount(gray(i) ^ gray(i + 1)) == 1);
        CHECK(grayInverse(gray(i)) == i && gray(i) < 1u << 20);
        CHECK((gray(i) ^ gray(i + 1)) == 1u << __builtin_ctz(i + 1));
    }
    CHECK(grayInverse(gray(UINT_MAX)) == UINT_MAX);
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 10;
        vector<long long> a(n);
        for (auto& x : a) x = (long long)(rng() % 201) - 100;
        long long target = (long long)(rng() % 601) - 300, best = LLONG_MAX;
        for (int m = 0; m < 1 << n; m++) {
            long long s = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i];
            best = min(best, abs(target - s));
        }
        CHECK(closestSubsetSum(a, target) == best);
    }

    double t = now();
    vector<long long> value(1 << 16);
    for (auto& v : value) v = rng() % 1000000;
    CHECK(bestSplit(16, value) > 0);
    cerr << "3^16 split " << now() - t << "\n"; t = now();
    vector<long long> a(28);
    for (auto& x : a) x = rng() % 1000000000000ULL;
    long long gap = closestSubsetSum(a, 5000000000000LL);
    CHECK(gap >= 0 && gap < 1000000000);
    cerr << "2^28 gray " << now() - t << "\n"; t = now();
    CHECK(masksWithKOnes(26, 13).size() == 10400600);
    cerr << "C(26,13) masks " << now() - t << "\n";
    CHECK(now() - t < 3);
}
