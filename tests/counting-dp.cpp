#include "counting-dp/distinct_subsequences.hpp"
#include "counting-dp/partitions.hpp"
#include "counting-dp/bounded_sums.hpp"
#include "counting-dp/zigzag.hpp"
#include "counting-dp/peaks.hpp"
#include "counting-dp/smooth_orders.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
const long long P = 1000000007;

void partitionsInto(int left, int biggest, long long& count) {
    if (left == 0) { count++; return; }
    for (int x = min(left, biggest); x >= 1; x--) partitionsInto(left - x, x, count);
}

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        int n = rng() % 11, letters = 1 + rng() % 3;
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % letters);
        set<string> all;
        for (int m = 0; m < 1 << n; m++) {
            string t;
            for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i];
            all.insert(t);
        }
        CHECK(countDistinctSubsequences(s, P) == (long long)all.size());
        CHECK(countDistinctSubsequences(s, 7) == (long long)all.size() % 7);
    }
    for (int n = 0; n <= 45; n++) {
        auto p = partitionNumbers(n, P);
        for (int s = 0; s <= n; s++) {
            long long c = 0;
            partitionsInto(s, s, c);
            CHECK(p[s] == c % P);
        }
    }
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 6, K = rng() % 13;
        vector<int> cap(n);
        for (auto& c : cap) c = rng() % 6;
        long long c = 0;
        function<void(int, int)> go = [&](int i, int left) {
            if (left < 0) return;
            if (i == n) { c += left == 0; return; }
            for (int x = 0; x <= cap[i]; x++) go(i + 1, left - x);
        };
        go(0, K);
        CHECK(c == countBoundedSums(cap, K, P));
    }
    for (int n = 1; n <= 8; n++) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        long long zig = 0;
        vector<long long> peaks(n, 0);
        do {
            bool ok = true;
            for (int i = 0; i + 1 < n; i++) ok &= i % 2 == 0 ? p[i] < p[i + 1] : p[i] > p[i + 1];
            zig += ok;
            int k = 0;
            for (int i = 1; i + 1 < n; i++) k += p[i] > p[i - 1] && p[i] > p[i + 1];
            peaks[k]++;
        } while (next_permutation(p.begin(), p.end()));
        CHECK(zig == countZigzag(n, P));
        CHECK(peaks == countByPeaks(n, P));
    }
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 7;
        set<int> vals;
        while ((int)vals.size() < n) vals.insert((int)(rng() % 15) - 5);
        vector<int> a(vals.begin(), vals.end()), q = a;
        int limit = (int)(rng() % 40) - 1;
        long long c = 0;
        do {
            int s = 0;
            for (int i = 0; i + 1 < n; i++) s += abs(q[i] - q[i + 1]);
            c += s <= limit;
        } while (next_permutation(q.begin(), q.end()));
        shuffle(a.begin(), a.end(), rng);
        CHECK(c == countSmoothOrders(a, limit, P));
    }
    string big(1000000, 'a');
    for (auto& c : big) c = 'a' + rng() % 26;
    countDistinctSubsequences(big, P);
    CHECK(partitionNumbers(200000, P)[100] == 190569292);
    countBoundedSums(vector<int>(500, 700), 100000, P);
    countZigzag(5000, P);
    countByPeaks(400, P);
    vector<int> a(100);
    iota(a.begin(), a.end(), 1);
    countSmoothOrders(a, 1000, P);
}
