// LOJ 10223 「一本通 6.5 练习 1」Fibonacci (原题 POJ 3070)
// 多组 n (以 -1 结束)，求 F_n mod 10^4，0 <= n <= 1e9
// 做法：矩阵快速幂 [[1,1],[1,0]]^n = [[F_{n+1},F_n],[F_n,F_{n-1}]]
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 10000;

struct Mat {
    ll a, b, c, d; // [[a,b],[c,d]]
};

static inline Mat mul(const Mat &x, const Mat &y) {
    Mat r;
    r.a = (x.a * y.a + x.b * y.c) % MOD;
    r.b = (x.a * y.b + x.b * y.d) % MOD;
    r.c = (x.c * y.a + x.d * y.c) % MOD;
    r.d = (x.c * y.b + x.d * y.d) % MOD;
    return r;
}

static inline int fibMod(ll n) {
    if (n <= 0) return 0;
    Mat base{1, 1, 1, 0};
    Mat res{1, 0, 0, 1};
    while (n) {
        if (n & 1) res = mul(res, base);
        base = mul(base, base);
        n >>= 1;
    }
    return (int)res.b; // F_n
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    unordered_map<ll, int> memo;
    memo.reserve(1024);
    while (cin >> n) {
        if (n < 0) break;
        auto it = memo.find(n);
        int v;
        if (it != memo.end()) {
            v = it->second;
        } else {
            v = fibMod(n);
            memo.emplace(n, v);
        }
        cout << v << '\n';
    }
    return 0;
}
