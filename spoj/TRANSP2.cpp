#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000003;
const int MAXN = 1000000;

int pow2[MAXN + 1];
int inv[MAXN + 1];
int phi[MAXN + 1];
int spf[MAXN + 1];

void precompute() {
    pow2[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }
    inv[1] = 1;
    for (int i = 2; i <= MAXN; ++i) {
        inv[i] = (long long)(MOD - MOD / i) * inv[MOD % i] % MOD;
    }
    for (int i = 0; i <= MAXN; ++i) spf[i] = i;
    for (int i = 2; i * i <= MAXN; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= MAXN; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
    phi[1] = 1;
    for (int i = 2; i <= MAXN; ++i) {
        int p = spf[i];
        int m = i;
        int pk = 1;
        while (m % p == 0) {
            m /= p;
            pk *= p;
        }
        if (m == 1) {
            phi[i] = i - i / p;
        } else {
            phi[i] = phi[pk] * phi[m];
        }
    }
}

vector<int> get_divisors(int n) {
    vector<int> divs;
    divs.push_back(1);
    int x = n;
    while (x > 1) {
        int p = spf[x];
        int cnt = 0;
        while (x % p == 0) { x /= p; cnt++; }
        int sz = (int)divs.size();
        int mul = 1;
        for (int k = 1; k <= cnt; ++k) {
            mul *= p;
            for (int i = 0; i < sz; ++i) divs.push_back(divs[i] * mul);
        }
    }
    return divs;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();
    int c;
    cin >> c;
    while (c--) {
        int a, b;
        cin >> a >> b;
        int n = a + b;
        if (a == 0 || b == 0 || n == 0) {
            cout << 0 << '\n';
            continue;
        }
        int g = __gcd(a, b);
        int L = n / g;
        vector<int> divs = get_divisors(L);
        long long sum = 0;
        for (int d : divs) {
            int exp = g * (L / d);
            long long term = (long long)phi[d] * pow2[exp] % MOD;
            sum = (sum + term) % MOD;
        }
        long long cycles = sum * inv[L] % MOD;
        long long ans = (pow2[n] - cycles) % MOD;
        if (ans < 0) ans += MOD;
        cout << ans << '\n';
    }
    return 0;
}
