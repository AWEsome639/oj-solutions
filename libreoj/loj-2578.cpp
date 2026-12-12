#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int MAXN = 55;

long long ksm(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long fac[MAXN], f[MAXN], pre[MAXN], suf[MAXN];
int K;

long long calc(long long x) {
    if (x <= K + 2) return f[x];
    pre[0] = 1;
    for (int i = 1; i <= K + 2; i++) pre[i] = pre[i - 1] * (x - i) % MOD;
    suf[K + 3] = 1;
    for (int i = K + 2; i >= 1; i--) suf[i] = suf[i + 1] * (x - i) % MOD;
    long long res = 0;
    for (int i = 1; i <= K + 2; i++) {
        long long num = pre[i - 1] * suf[i + 1] % MOD;
        long long den = fac[i - 1] * fac[K + 2 - i] % MOD;
        if ((K + 2 - i) & 1) den = (MOD - den) % MOD;
        res = (res + f[i] * num % MOD * ksm(den, MOD - 2) % MOD) % MOD;
    }
    return (res + MOD) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    fac[0] = 1;
    for (int i = 1; i < MAXN; i++) fac[i] = fac[i - 1] * i % MOD;

    int T;
    cin >> T;
    while (T--) {
        long long n;
        int m;
        cin >> n >> m;
        vector<long long> a(m + 1);
        map<long long, int> ma;
        for (int i = 1; i <= m; i++) {
            cin >> a[i];
            ma[a[i]] = 1;
        }
        sort(a.begin() + 1, a.end());

        int k = m + 1;
        while (ma.count(n)) {
            ma.erase(n);
            n--;
            k--;
            m--;
        }
        K = k;

        f[0] = 0;
        for (int i = 1; i <= K + 2; i++) f[i] = (f[i - 1] + ksm(i, K)) % MOD;

        long long ans = calc(n);
        for (int i = 1; i <= m; i++) ans = (ans - ksm(a[i], K)) % MOD;
        for (int i = 1; i <= m; i++) ans = (ans + calc(n - a[i])) % MOD;
        for (int i = 1; i <= m; i++)
            for (int j = 1; j < i; j++)
                ans = (ans - ksm(a[i] - a[j], K)) % MOD;
        cout << (ans + MOD) % MOD << "\n";
    }
    return 0;
}
