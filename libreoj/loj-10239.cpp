// LibreOJ #10239 「一本通 6.6 练习 10」有趣的数列
// 答案 = Catalan(n) = C(2n,n)/(n+1) = C(2n,n) - C(2n,n+1)。
// P 不保证是质数（2 <= P <= 1e9），除法不能取逆元：
// 用线性筛出 2n 以内所有素数，Legendre 公式求
//   e_p = v_p((2n)!) - 2*v_p(n!) - v_p(n+1)
// 再逐素数算 p^{e_p} mod P，乘起来即为答案。
// 复杂度 O(n) 筛 + O(pi(2n) log n) 素因子处理，约 O(n log log n)。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ll n, P;
    if (!(cin >> n >> P)) return 0;

    // 明文约束 1 <= n <= 1e6, 2 <= P <= 1e9；
    // n = 0 时 Catalan(0) = 1（端点，非静默钳位）。
    if (n <= 0) { cout << 1 % P << "\n"; return 0; }

    int N = (int)(2 * n);                 // 2n <= 2e6
    vector<char> composite(N + 1, 0);
    for (int i = 2; (ll)i * i <= N; ++i) {
        if (composite[i]) continue;
        for (ll j = (ll)i * i; j <= N; j += i) composite[(size_t)j] = 1;
    }

    ll ans = 1 % P;
    for (int p = 2; p <= N; ++p) {
        if (composite[p]) continue;

        // e = v_p(Catalan(n))
        ll e = 0;
        for (ll q = p; q <= N; q *= p) e += N / q;   // v_p((2n)!)
        for (ll q = p; q <= n; q *= p) e -= 2 * (n / q); // - 2*v_p(n!)
        ll m = n + 1;
        while (m % p == 0) { --e; m /= p; }           // - v_p(n+1)

        if (e <= 0) continue;                         // @ 数学上 e >= 0；见注释

        ll base = (ll)p % P, pw = 1 % P;              // p^e mod P
        while (e > 0) {
            if (e & 1) pw = pw * base % P;
            base = base * base % P;                   // (P-1)^2 < 1e18 < 9.22e18
            e >>= 1;                                  // ll 移位；e < 2^63
        }
        ans = ans * pw % P;
    }
    cout << ans % P << "\n";
    return 0;
}
