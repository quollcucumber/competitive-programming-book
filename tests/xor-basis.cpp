#include "xor-basis/xor_basis.hpp"
#include "xor-basis/kth.hpp"
#include "xor-basis/range_basis.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937_64 rng(6);
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 8, bits = 1 + rng() % 6;
        XorBasis basis;
        set<long long> can = {0};
        for (int i = 0; i < n; i++) {
            long long x = rng() % (1 << bits);
            bool isNew = !can.count(x);
            CHECK(basis.insert(x) == isNew);
            set<long long> more = can;
            for (long long y : can) more.insert(x ^ y);
            can = more;
        }
        CHECK((int)can.size() == 1 << basis.rank);
        for (int x = 0; x < (1 << bits); x++) {
            CHECK((basis.reduce(x) == 0) == (bool)can.count(x));
            long long best = 0;
            for (long long y : can) best = max(best, x ^ y);
            CHECK(basis.maxXor(x) == best);
        }
        OrderedXors sorted(basis);
        CHECK(sorted.count() == (long long)can.size());
        int k = 0;
        for (long long y : can) CHECK(sorted.kth(k++) == y);
    }
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 10, bits = 1 + rng() % 5;
        vector<int> a(n);
        for (auto& x : a) x = rng() % (1 << bits);
        RangeXorBasis R(a);
        for (int l = 0; l < n; l++) {
            set<int> can = {0};
            for (int r = l; r < n; r++) {
                set<int> more = can;
                for (int y : can) more.insert(a[r] ^ y);
                can = more;
                CHECK(R.maxXor(l, r) == *can.rbegin());
                int rank = 0;
                for (int b = 0; b < 30; b++) rank += R.at[r].vec[b] && R.at[r].pos[b] >= l;
                CHECK((int)can.size() == 1 << rank);
            }
        }
    }
    CHECK(RangeXorBasis({}).at.empty());
    XorBasis big;
    for (int i = 0; i < 1000000; i++) big.insert(rng() >> 4);
    CHECK(big.rank == 60 && big.maxXor() == (1LL << 60) - 1);
    CHECK(OrderedXors(big).kth(123456789012345LL) == 123456789012345LL);
    vector<int> a(500000);
    for (auto& x : a) x = rng() >> 34;
    RangeXorBasis R(a);
    for (int q = 0; q < 500000; q++) {
        int l = rng() % a.size(), r = rng() % a.size();
        if (l > r) swap(l, r);
        if (r - l > 200) CHECK(R.maxXor(l, r) == (1 << 30) - 1);
        if (l == r) CHECK(R.maxXor(l, r) == a[l]);
    }
}
