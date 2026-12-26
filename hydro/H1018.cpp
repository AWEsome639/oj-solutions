#include <bits/stdc++.h>
using namespace std;

const int N = 1100000;
// const int V = ;
const int mod = 998244353;
typedef unsigned us;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair <int, int> pii;
typedef vector <int> vi;
typedef vector <pii> vpi;
typedef vector <ll> vl;
template <class T> using pq = priority_queue <T>;
template <class T> using pqg = priority_queue <T, vector <T>, greater <T> >;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)

#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pb push_back

template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b, 0); }
template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b, 0); }

namespace IO {
    // char buf[1 << 23], *p1 = buf, *p2 = buf;
    // #define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2) ? EOF : *p1++)
    template <class T> void rd(T &a, unsigned c = 0) {
        while (c = getchar(), c < 48 || c > 57);
        for (a = 0; c >= 48 && c <= 57; c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
    }
    template <class T> void wrt(T x) { if (x > 9) wrt(x / 10); putchar(x % 10 ^ 48); }
} using IO::rd; using IO::wrt;

namespace Pollard {
    mt19937_64 rad(time(0));
    typedef __int128 big;
    const ll tester[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    ll qpw(ll a, ll b, ll p) {
        ll R = 1;
        for (; b; b >>= 1) {
            if (b & 1) R = (big)R * a % p;
            a = (big)a * a % p;
        }
        return R;
    }
    int MR(ll n) {
        if (n <= 2 || !(n & 1)) return n == 2;
        ll d = n - 1; int r = 0;
        while (!(d & 1)) d >>= 1, r++;
        for (auto x : tester) {
            if (!(x % n)) continue;
            ll y = qpw(x, d, n);
            if (y == 1) continue;
            int flg = 1;
            repr(i, 0, r) {
                if (y == n - 1) { flg = 0; break; }
                y = (big)y * y % n;
            }
            if (flg) return 0;
        }
        return 1;
    }
    ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
    inline ll f(ll x, ll c, ll n) { return ((big)x * x + c) % n; }
    ll pr(ll n) {
        ll c = rad() % (n - 1) + 1, s = 0, t = 0;
        for (int gl = 1; ; s = t, gl <<= 1) {
            ll fac = 1;
            rep(i, 1, gl) {
                t = f(t, c, n);
                fac = (big)fac * abs(s - t) % n;
                if (!fac) return n;
                if (!(i >> 7)) {
                    ll d = gcd(fac, n);
                    if (d > 1) return d;
                }
            }
            ll d = gcd(fac, n);
            if (d > 1) return d;
        }
    }
    vector <ll> facize(ll n) {
        if (n == 1) return {};
        if (MR(n)) return {n};
        ll d;
        do d = pr(n); while (d == n);
        vector <ll> p = facize(d), q = facize(n / d), R;
        int s = 0, t = 0;
        while (s < p.size() && t < q.size()) {
            if (p[s] < q[t]) R.pb(p[s++]);
            else R.pb(q[t++]);
        }
        while (s < p.size()) R.pb(p[s++]);
        while (t < q.size()) R.pb(q[t++]);
        return R;
    }
} using Pollard::MR;
using Pollard::facize;

int m, t, a[N], b[N], C[N], d[N], e[N];
ll c;
int fac[N], fiv[N];

template <class T> int qpw(T a, int b) {
    a %= mod;
    int R = 1;
    for (; b; b >>= 1) {
        if (b & 1) R = 1ll * R * a % mod;
        a = 1ll * a * a % mod;
    }
    return R;
}
int rev[N];
void ntt(int *a, int tot, int inv) {
    repr(i, 0, tot) {
        rev[i] = rev[i >> 1] >> 1 | (i & 1 ? tot >> 1 : 0);
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }
    for (int mid = 1; mid < tot; mid <<= 1) {
        int g = qpw(3, (mod - 1) / (mid << 1));
        for (int i = 0; i < tot; i += mid << 1) {
            for (int j = 0, G = 1; j < mid; j++, G = 1ll * G * g % mod) {
                int x = a[i | j], y = 1ll * a[i | j | mid] * G % mod;
                a[i | j] = (x + y) % mod, a[i | j | mid] = (x - y + mod) % mod;
            }
        }
    }
    if (inv) {
        reverse(a + 1, a + tot);
        int k = qpw(tot, mod - 2);
        repr(i, 0, tot) a[i] = 1ll * a[i] * k % mod;
    }
}
void getInv(int *a, int *b, int *c, int *d, int n) {
    rep(i, 0, 4 * n) b[i] = c[i] = d[i] = 0;
    b[0] = qpw(a[0], mod - 2);
    int now = 1;
    while (now < n) {
        now <<= 1;
        repr(i, 0, now) c[i] = a[i], d[i] = b[i];
        int tot = now << 1;
        ntt(c, tot, 0), ntt(d, tot, 0);
        repr(i, 0, tot) c[i] = 1ll * c[i] * d[i] % mod * d[i] % mod;
        ntt(c, tot, 1);
        repr(i, 0, now) b[i] = (2 * b[i] % mod - c[i] + mod) % mod;
    }
    rep(i, n, now) b[i] = 0;
    rep(i, 0, 4 * n) c[i] = d[i] = 0;
}
void chirpz(int *a, int *b, int n, int c, int t) {
    memset(b, 0, sizeof(int) * N);
    int n2 = n + t;
    rep(i, 0, n2) b[i] = qpw(c, 1ll * i * (i - 1) / 2 % (mod - 1));
    rep(i, 0, n) a[i] = 1ll * a[i] * qpw(c, mod - 1 - 1ll * i * (i - 1) / 2 % (mod - 1)) % mod;
    reverse(a, a + n + 1);
    int tot = 1; while (tot <= n2 + n) tot <<= 1;
    ntt(a, tot, 0), ntt(b, tot, 0);
    repr(i, 0, tot) b[i] = 1ll * a[i] * b[i] % mod;
    ntt(b, tot, 1);
    rep(i, 0, t) b[i] = 1ll * qpw(c, mod - 1 - 1ll * i * (i - 1) / 2 % (mod - 1)) * b[i + n] % mod;
}

void solve() {
    repr(i, fac[0] = 1, N) fac[i] = 1ll * fac[i - 1] * i % mod;
    fiv[N - 1] = qpw(fac[N - 1], mod - 2);
    per(i, N - 2, 0) fiv[i] = fiv[i + 1] * (i + 1ll) % mod;

    rd(m), rd(c), rd(t);
    int sm = 0;
    repr(i, 0, m) rd(a[i]), sm = (sm + a[i]) % mod, a[i] = 1ll * a[i] * fac[i] % mod;
    sm = (sm - a[0] + mod) % mod;
    repr(i, 0, m) C[i] = fiv[i + 1];
    getInv(C, b, d, e, m);
    vector <ll> div = facize(c);
    div.erase(unique(div.begin(), div.end()), div.end());
    repr(i, 0, m) {
        int vl = 1;
        for (auto x : div) vl = 1ll * vl * (1 - qpw(x % mod, i - 1 + mod - 1) + mod) % mod;
        b[i] = 1ll * b[i] * vl % mod;
    }
    reverse(b, b + m + 1);
    int tot = 1; while (tot <= 2 * m) tot <<= 1;
    // repr(i, 0, tot) cout << a[i] << " "; cout << endl;
    // repr(i, 0, tot) cout << b[i] << " "; cout << endl;
    ntt(a, tot, 0), ntt(b, tot, 0);
    repr(i, 0, tot) a[i] = 1ll * a[i] * b[i] % mod;
    ntt(a, tot, 1);
    rep(i, 1, m) {
        a[i] = 1ll * a[i + m - 1] * fiv[i] % mod;
    }
    rep(i, m + 1, tot) a[i] = 0;
    a[0] = 0;
    // rep(i, 0, m) cout << a[i] << " "; cout << endl;
    chirpz(a, b, m, c % mod, t);
    if (c == 1) {
        rep(i, 1, t) b[i] = (b[i] + sm) % mod;
    }
    rep(i, 1, t) wrt(b[i]), putchar(10);
}
int main() {
    int T = 1;
    if (0) rd(T);
    while (T--) solve();
}
