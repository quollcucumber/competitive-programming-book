#include "burnside-polya/necklaces.hpp"
#include "burnside-polya/group.hpp"
#include "burnside-polya/given_counts.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// Number of classes of colourings under the group, found by marking whole orbits.
long long bruteOrbits(const vector<Perm>& group, int n, int k, const vector<int>* counts = nullptr) {
    set<vector<int>> seen;
    long long classes = 0;
    vector<int> col(n, 0);
    while (true) {
        bool wanted = true;
        if (counts)
            for (int c = 0; c < k; c++) wanted &= count(col.begin(), col.end(), c) == (*counts)[c];
        if (wanted && !seen.count(col)) {
            classes++;
            for (auto& g : group) {
                vector<int> image(n);
                for (int i = 0; i < n; i++) image[g[i]] = col[i];
                seen.insert(image);
            }
        }
        int i = 0;
        while (i < n && ++col[i] == k) col[i++] = 0;
        if (i == n) break;
    }
    return classes;
}

int main() {
    for (int n = 1; n <= 8; n++) {
        Perm rot(n), flip(n);
        for (int i = 0; i < n; i++) rot[i] = (i + 1) % n, flip[i] = n - 1 - i;
        auto C = generateGroup({rot}), D = generateGroup({rot, flip});
        CHECK((int)C.size() == n);
        if (n >= 3) CHECK((int)D.size() == 2 * n);
        for (int k = 1; k <= (n <= 6 ? 4 : 3); k++) {
            long long a = bruteOrbits(C, n, k), b = bruteOrbits(D, n, k);
            CHECK(necklaces(n, k) == a && countOrbits(C, k) == a);
            CHECK(bracelets(n, k) == b && countOrbits(D, k) == b);
        }
    }
    // necklaces for larger n against the plain sum over all n rotations
    for (int n = 1; n <= 600; n++) {
        long long sum = 0;
        for (int r = 0; r < n; r++) sum += power(7, __gcd(r, n));
        CHECK(necklaces(n, 7) == sum % MOD * power(n, MOD - 2) % MOD);
    }
    CHECK(necklaces(1000000000, 1) == 1 && bracelets(999999999, 1) == 1);
    // random groups, plain and with given colour counts
    mt19937 rng(3);
    for (int it = 0; it < 1500; it++) {
        int n = 1 + rng() % 6, k = 1 + rng() % 3;
        vector<Perm> gens(1 + rng() % 2, Perm(n));
        for (auto& g : gens) iota(g.begin(), g.end(), 0), shuffle(g.begin(), g.end(), rng);
        auto G = generateGroup(gens);
        CHECK(countOrbits(G, k) == bruteOrbits(G, n, k));
        vector<int> cnt(k, 0);
        for (int i = 0; i < n; i++) cnt[rng() % k]++;
        CHECK(countOrbitsWithCounts(G, cnt) == bruteOrbits(G, n, k, &cnt));
    }
    // cube faces: 0 up, 1 down, 2 front, 3 back, 4 left, 5 right
    Perm turn = {0, 1, 5, 4, 2, 3};  // about the vertical axis
    Perm tip = {2, 3, 1, 0, 4, 5};   // about the left-right axis
    auto cube = generateGroup({turn, tip});
    CHECK(cube.size() == 24);
    map<vector<int>, int> types;
    for (auto& g : cube) types[cycleType(g)]++;
    CHECK((types == map<vector<int>, int>{{{1, 1, 1, 1, 1, 1}, 1}, {{1, 1, 4}, 6},
          {{1, 1, 2, 2}, 3}, {{3, 3}, 8}, {{2, 2, 2}, 6}}));
    CHECK(countOrbits(cube, 2) == 10 && countOrbits(cube, 3) == 57);
    CHECK(bruteOrbits(cube, 6, 3) == 57);
    CHECK(countOrbitsWithCounts(cube, {2, 2, 2}) == 6);
    CHECK(countOrbitsWithCounts(cube, {1, 1, 1, 1, 1, 1}) == 30);
    Perm swapTwo(8), rotate(8);  // all 40320 permutations of 8 places: a big group
    iota(swapTwo.begin(), swapTwo.end(), 0);
    swap(swapTwo[0], swapTwo[1]);
    for (int i = 0; i < 8; i++) rotate[i] = (i + 1) % 8;
    auto all = generateGroup({swapTwo, rotate});
    CHECK(all.size() == 40320 && countOrbits(all, 5) == 495);  // C(12, 4) multisets
}
