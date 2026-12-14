#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

const int N = 100005;
int n, prime[N], notPrime[N], cnt;
ull a[N], b[N], c[N], d[N], e[N], f[N], s[N], t[N], w[N], pp[N], ans;

ull gcd(ull x, ull y) { return y ? gcd(y, x % y) : x; }

// Mobius transform: f' = f * mu
void F(ull *f, int N) {
    for (int j = 1; j <= cnt && prime[j] <= N; j++)
        for (int i = N / prime[j]; i; i--)
            f[i * prime[j]] -= f[i];
}
// divisor zeta: G(n) = sum_{n|d} f(d)
void G(ull *f, int N) {
    for (int j = 1; j <= cnt && prime[j] <= N; j++)
        for (int i = N / prime[j]; i; i--)
            f[i] += f[i * prime[j]];
}
// multiplier zeta: f[i*p] += f[i]
void H(ull *f, int N) {
    for (int j = 1; j <= cnt && prime[j] <= N; j++)
        for (int i = 1; i * prime[j] <= N; i++)
            f[i * prime[j]] += f[i];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int i = 1; i <= n; i++) cin >> c[i];
    for (int i = 1; i <= n; i++) cin >> d[i];
    for (int i = 1; i <= n; i++) cin >> e[i];
    for (int i = 1; i <= n; i++) cin >> f[i];

    for (int i = 2; i <= n; i++) {
        if (!notPrime[i]) prime[++cnt] = i;
        for (int j = 1; j <= cnt && i * prime[j] <= n; j++) {
            notPrime[i * prime[j]] = 1;
            if (!(i % prime[j])) break;
        }
    }

    F(e, n);
    F(f, n);
    G(c, n);

    for (int i = 1, m; i <= n; i++) {
        m = n / i;
        for (int j = 1; j <= m; j++) {
            pp[j] = a[j * i];
            t[j] = b[j * i];
            w[j] = d[j * i];
        }
        F(w, m);

        for (int x = 1; x * x <= m; x++) {
            memset(s, 0, (m + 1) << 3);
            for (int j = x; j <= m; j += x) s[j] = pp[j];
            G(s, m);
            for (int j = 1; j <= m; j++) s[j] *= w[j];
            H(s, m);
            for (int j = 1; j <= m; j++) s[j] *= t[j];
            G(s, m);
            for (int y = x; x * y <= m; y++)
                if (gcd(x, y) == 1)
                    ans += e[x * i] * f[y * i] * c[x * y * i] * s[y];

            memset(s, 0, (m + 1) << 3);
            for (int j = x; j <= m; j += x) s[j] = t[j];
            G(s, m);
            for (int j = 1; j <= m; j++) s[j] *= w[j];
            H(s, m);
            for (int j = 1; j <= m; j++) s[j] *= pp[j];
            G(s, m);
            for (int y = x + 1; x * y <= m; y++)
                if (gcd(x, y) == 1)
                    ans += e[y * i] * f[x * i] * c[x * y * i] * s[y];
        }
    }

    cout << ans << '\n';
    return 0;
}
