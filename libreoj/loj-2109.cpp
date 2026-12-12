#include <bits/stdc++.h>
using namespace std;

typedef long long int64;
const int MOD = 1000000007;
const int MAXN = 3000005;

int inc(int a, int b) { return a + b >= MOD ? a + b - MOD : a + b; }
int mul(int a, int b) { return (int64)a * b % MOD; }

int fac[MAXN], invfac[MAXN], inv[MAXN], N, M, ans, x;

int C(int n, int m) {
    if (n < m || m < 0) return 0;
    return mul(fac[n], mul(invfac[m], invfac[n - m]));
}

// number of one-dimensional random walks from 0 to y in x steps (+1/-1)
int F(int n, int m) {
    if (((n - m) & 1) || m > n) return 0;
    return C(n, (n - m) / 2);
}

// reflect the target repeatedly against the two forbidden boundaries
void Calc(int y, int y1, int y2) {
    while (true) {
        y = 2 * y1 - y;
        y2 = 2 * y1 - y2;
        if (abs(y) > x) break;
        ans = inc(ans, MOD - F(x, y));
        y = 2 * y2 - y;
        y1 = 2 * y2 - y1;
        if (abs(y) > x) break;
        ans = inc(ans, F(x, y));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;

    inv[1] = 1;
    for (int i = 2; i < MAXN; ++i)
        inv[i] = mul(inv[MOD % i], MOD - MOD / i);
    fac[0] = invfac[0] = 1;
    for (int i = 1; i < MAXN; ++i) {
        fac[i] = mul(fac[i - 1], i);
        invfac[i] = mul(invfac[i - 1], inv[i]);
    }

    x = 2 * N + M + 1;
    ans = inc(ans, F(x, M + 1));
    Calc(M + 1, -1, M + 2);
    Calc(M + 1, M + 2, -1);
    cout << ans << '\n';
    return 0;
}
