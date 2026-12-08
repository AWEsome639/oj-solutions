// loj-2045 「CQOI2016」密钥破解
// 题意：RSA 式加密，给出公钥 (N,e) 与密文 c，要求破解出私钥 d 并解密：
//       N=pq, r=(p-1)(q-1), ed ≡ 1 (mod r), 输出 d 和 n=c^d mod N。
//       1 <= e,N,c <= 2^62。
// 做法：
//   1) 用 Miller-Rabin(确定性底数) + Pollard-Rho 分解 N = p*q；
//   2) r = (p-1)(q-1)，扩展欧几里得求 d = e^{-1} mod r；
//   3) 快速幂求 n = c^d mod N（用 __int128 做模乘防溢出）。
#include <cstdio>
#include <cstdlib>
using namespace std;

typedef unsigned long long ull;
typedef long long ll;

static inline ull mulmod(ull a, ull b, ull m) {
    return (ull)((__uint128_t)a * b % m);
}

static ull powmod(ull a, ull e, ull m) {
    ull r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

static ull gcdll(ull a, ull b) {
    while (b) {
        ull t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static bool isPrime(ull n) {
    if (n < 2) return false;
    static const ull smallPr[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; i++) {
        if (n % smallPr[i] == 0) return n == smallPr[i];
    }
    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    for (int i = 0; i < 12; i++) {
        ull a = smallPr[i];
        if (a >= n) continue;
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int j = 1; j < s; j++) {
            x = mulmod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

static ull pollard(ull n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    static ull seed = 12345;
    while (true) {
        seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
        ull c = seed % (n - 1) + 1;
        seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
        ull x = seed % (n - 1) + 1;
        ull y = x;
        ull d = 1;
        while (d == 1) {
            x = (mulmod(x, x, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            ull diff = x > y ? x - y : y - x;
            d = gcdll(diff, n);
        }
        if (d != n) return d;
    }
}

// 求 a^{-1} mod m（保证 gcd(a,m)=1）
static ll modinv(ll a, ll m) {
    __int128 r0 = m, r1 = a % m;
    __int128 t0 = 0, t1 = 1;
    while (r1) {
        __int128 q = r0 / r1;
        __int128 r2 = r0 - q * r1;
        r0 = r1;
        r1 = r2;
        __int128 t2 = t0 - q * t1;
        t0 = t1;
        t1 = t2;
    }
    t0 %= m;
    if (t0 < 0) t0 += m;
    return (ll)t0;
}

int main() {
    ull e, N, c;
    if (scanf("%llu %llu %llu", &e, &N, &c) != 3) return 0;
    ull p;
    if (N % 2 == 0)
        p = 2;
    else {
        p = pollard(N);
    }
    ull q = N / p;
    // r = (p-1)(q-1)
    ull r = (p - 1) * (q - 1);
    ll d = modinv((ll)(e % r), (ll)r);
    // 注意 e 与 r 互质；若 e % r == 0 时题目保证不会出现
    ull n = powmod(c % N, (ull)d, N);
    printf("%lld %llu\n", d, n);
    return 0;
}
