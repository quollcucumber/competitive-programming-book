#include "mobius-inversion/mobius_sieve.hpp"
#include "mobius-inversion/coprime_grid.hpp"
#include "mobius-inversion/dirichlet.hpp"
#include "mobius-inversion/divisor_transforms.hpp"
#include "mobius-inversion/gcd_convolution.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937_64 rng(4);
    for (int n = 0; n <= 300; n++) {
        auto mu = mobiusSieve(n);
        CHECK((int)mu.size() == n + 1);
        for (int m = 1; m <= n; m++) {
            int x = m, want = 1;
            for (int p = 2; p <= x; p++) if (x % p == 0) {
                x /= p; want = -want;
                if (x % p == 0) { want = 0; break; }
            }
            CHECK(mu[m] == want);
        }
    }
    CoprimeGrid grid(60);
    for (int a = 1; a <= 60; a++) for (int b = 1; b <= 75; b++) {
        vector<int> c(80, 0);
        for (int x = 1; x <= a; x++) for (int y = 1; y <= b; y++) c[__gcd(x, y)]++;
        CHECK(grid.coprime(a, b) == c[1]);
        for (int g = 1; g < 80; g++) CHECK(grid.withGcd(a, b, g) == c[g]);
    }
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 40;
        Arr f(n + 1), g(n + 1), h(n + 1, 0);
        for (auto& x : f) x = (int)(rng() % 21) - 10;
        for (auto& x : g) x = (int)(rng() % 5) - 2;
        for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (i * j <= n) h[i * j] += f[i] * g[j];
        CHECK(dirichlet(f, g) == h);
        if (n >= 1) {
            g[1] = 1;
            f[0] = 0;
            CHECK(dirichletDivide(dirichlet(f, g), g) == f);
        }
        vector<long long> a = f, b = f, up(n + 1, 0), down(n + 1, 0);
        a[0] = b[0] = 0;
        for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) {
            if (j % i == 0) up[i] += f[j];
            if (i % j == 0) down[i] += f[j];
        }
        sumOverMultiples(a); CHECK(a == up); undoMultiples(a);
        sumOverDivisors(b); CHECK(b == down); undoDivisors(b);
        for (int i = 1; i <= n; i++) CHECK(a[i] == f[i] && b[i] == f[i]);

        vector<long long> p(n + 1), q(n + 1), G(n + 1, 0), L(n + 1, 0);
        for (int i = 1; i <= n; i++) { p[i] = rng() % GMOD; q[i] = GMOD - 1 - rng() % 3; }
        for (long long i = 1; i <= n; i++) for (long long j = 1; j <= n; j++) {
            long long v = p[i] * q[j] % GMOD, d = __gcd(i, j);
            G[d] = (G[d] + v) % GMOD;
            if (i / d * j <= n) L[i / d * j] = (L[i / d * j] + v) % GMOD;
        }
        CHECK(gcdConvolution(p, q) == G && lcmConvolution(p, q) == L);
    }
    int n = 1000000;                                   // full size
    CoprimeGrid big(5000000);
    long long s = 0;
    for (int i = 0; i < 1000; i++) s += big.coprime(5000000 - i, 4000000 + i);
    CHECK(s > 0);
    vector<long long> p(n + 1, GMOD - 1), q(n + 1, GMOD - 1);
    p[0] = q[0] = 0;
    auto c = gcdConvolution(p, q);
    CHECK(c[1] == big.coprime(n, n) % GMOD);
    lcmConvolution(p, q);
}
