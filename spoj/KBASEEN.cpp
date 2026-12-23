#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
static u64 mulmod(u64 a, u64 b, u64 m) { return (u64)((u128)a * b % m); }
static u64 addmod(u64 a, u64 b, u64 m) { return (u64)(((u128)a + b) % m); }
struct Mat {
    u64 a00, a01, a10, a11;
};
static Mat mulMat(const Mat &x, const Mat &y, u64 m) {
    Mat r;
    r.a00 = addmod(mulmod(x.a00, y.a00, m), mulmod(x.a01, y.a10, m), m);
    r.a01 = addmod(mulmod(x.a00, y.a01, m), mulmod(x.a01, y.a11, m), m);
    r.a10 = addmod(mulmod(x.a10, y.a00, m), mulmod(x.a11, y.a10, m), m);
    r.a11 = addmod(mulmod(x.a10, y.a01, m), mulmod(x.a11, y.a11, m), m);
    return r;
}
static Mat powMat(Mat base, u64 e, u64 m) {
    Mat res{1 % m, 0, 0, 1 % m};
    while (e > 0) {
        if (e & 1ULL) res = mulMat(res, base, m);
        base = mulMat(base, base, m);
        e >>= 1;
    }
    return res;
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        u64 n, k, m;
        scanf("%llu %llu %llu", &n, &k, &m);
        if (m == 1) { out += "0\n"; continue; }
        if (n == 1) { out += to_string(k % m) + "\n"; continue; }
        u64 first = (k - 1) % m;
        Mat trans{(k - 1) % m, (k - 1) % m, 1 % m, 0};
        Mat p = powMat(trans, n - 1, m);
        u64 a = mulmod(p.a00, first, m);
        u64 b = mulmod(p.a10, first, m);
        u64 ans = addmod(a, b, m);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
