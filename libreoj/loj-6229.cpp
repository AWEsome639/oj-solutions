// LibreOJ #6229 这是一道简单的数学题
// F(n) = sum_{i=1..n} sum_{j=1..i} lcm(i,j)/gcd(i,j),  n <= 1e9,  mod 1e9+7
//
// 推导:
//   令 g = gcd(i,j), i = g*a, j = g*b, gcd(a,b)=1, 则 lcm/gcd = (gab)/g = a*b.
//   b <= a 且 a*g <= n  =>  F(n) = sum_{g=1..n} S(floor(n/g)),
//   S(m) = sum_{1<=b<=a<=m, gcd(a,b)=1} a*b
//        = 1 + (1/2) * sum_{a=2..m} a^2*phi(a)      (a>=2 时约简剩余类成对, 每对和为 a)
//        = (G(m)+1)/2,      G(m) = sum_{a<=m} a^2*phi(a).
//   故 2F(n) = n + sum_{g=1..n} G(floor(n/g)).
//
//   G 用杜教筛:  f(a)=a^2 phi(a),  (f * id_2)(n) = n^2 * sum_{d|n} phi(d) = n^3.
//   =>  sum_{d<=n} d^2 * G(floor(n/d)) = sum_{i<=n} i^3 = (n(n+1)/2)^2
//   =>  G(n) = S3(n) - sum_{d=2..n} d^2 * G(floor(n/d)).
//   预处理 phi 到 n^{2/3}, 数论分块 + 记忆化, O(n^{2/3}).
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static const long long INV2 = 500000004LL;  // 2^{-1} mod MOD
static const long long INV6 = 166666668LL;  // 6^{-1} mod MOD
static const int SIEVE_MAX = 1000000;       // n <= 1e9 时约 n^{2/3}

static int K;                       // 实际线性筛上界
static vector<int> phi;             // phi[1..K]
static vector<int> prefG;           // prefG[x] = sum_{a<=x} a^2 phi(a) mod MOD
static vector<int> primes;
static vector<char> comp;
static unordered_map<long long, int> memoG;

void buildSieve(int n) {
    phi.assign(n + 1, 0);
    comp.assign(n + 1, 0);
    primes.clear();
    primes.reserve(n / 10 + 16);
    if (n >= 1) phi[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            phi[i] = i - 1;
        }
        for (size_t j = 0; j < primes.size(); ++j) {
            long long v = (long long)i * primes[j];
            if (v > n) break;
            comp[(int)v] = 1;
            if (i % primes[j] == 0) {
                phi[(int)v] = phi[i] * primes[j];
                break;
            }
            phi[(int)v] = phi[i] * (primes[j] - 1);
        }
    }
    prefG.assign(n + 1, 0);
    long long acc = 0;
    for (int i = 1; i <= n; ++i) {
        long long f = (long long)i * i % MOD * phi[i] % MOD;
        acc += f;
        if (acc >= MOD) acc -= MOD;
        prefG[i] = (int)acc;
    }
}

// sum_{k=1..m} k^2 mod MOD
static int sumSq(long long m) {
    if (m <= 0) return 0;
    long long a = m % MOD;
    long long b = (m + 1) % MOD;
    long long c = (2 * (m % MOD) + 1) % MOD;
    return (int)(a * b % MOD * c % MOD * INV6 % MOD);
}

// G(n) = sum_{k<=n} k^2 phi(k) mod MOD
int Gfunc(long long n) {
    if (n <= K) return prefG[(int)n];
    unordered_map<long long, int>::iterator it = memoG.find(n);
    if (it != memoG.end()) return it->second;
    // S3(n) = (n(n+1)/2)^2
    long long t = (n % MOD) * ((n + 1) % MOD) % MOD * INV2 % MOD;
    long long res = t * t % MOD;
    for (long long l = 2, r; l <= n; l = r + 1) {
        long long v = n / l;
        r = n / v;
        long long q = sumSq(r) - sumSq(l - 1);
        if (q < 0) q += MOD;
        res -= q * Gfunc(v) % MOD;
        if (res < 0) res += MOD;
    }
    int val = (int)res;
    memoG[n] = val;
    return val;
}

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    K = (int)min<long long>(n, SIEVE_MAX);
    buildSieve(K);
    memoG.reserve(1 << 17);

    // sum_{g=1..n} G(floor(n/g)), 数论分块
    long long acc = 0;
    for (long long l = 1, r; l <= n; l = r + 1) {
        long long v = n / l;
        r = n / v;
        long long cnt = (r - l + 1) % MOD;
        acc += cnt * Gfunc(v) % MOD;
        if (acc >= MOD) acc -= MOD;
    }
    long long ans = (acc + n % MOD) % MOD * INV2 % MOD;
    printf("%lld\n", ans);
    return 0;
}
