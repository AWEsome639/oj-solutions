#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static ll P;
static inline ll pw(ll b, ll e) {
    ll r = 1 % P; b %= P; if (b < 0) b += P;
    while (e > 0) { if (e & 1) r = r * b % P; b = b * b % P; e >>= 1; }
    return r;
}
static inline ll inv(ll a) { return pw(a, P - 2); }
typedef vector<ll> V;
static V trim(V a) { while (!a.empty() && a.back() == 0) a.pop_back(); return a; }
static V monic(V a) { if (a.empty()) return a; ll iv = inv(a.back()); for (auto &x : a) x = x * iv % P; return a; }

// a mod f, f monic (f.back()==1)
static V pmod(V a, const V &f) {
    int d = (int)f.size() - 1;
    a = trim(a);
    while (!a.empty() && (int)a.size() - 1 >= d) {
        int da = (int)a.size() - 1;
        ll coef = a[da], last = a.back();
        (void)last;
        int sh = da - d;
        for (int i = 0; i <= d; i++) {
            ll t = a[sh + i] - coef * f[i] % P;
            t %= P; if (t < 0) t += P;
            a[sh + i] = t;
        }
        // leading coefficient a[da] - coef=0
        a.pop_back();
        a = trim(a);
    }
    return a;
}
// exact division
static V pdiv_exact(V a, const V &b) {
    a = trim(a); int db = (int)b.size() - 1;
    if (db < 0) return V();
    if ((int)a.size() - 1 < db) return V();
    V q((int)a.size() - db, 0);
    ll ivl = inv(b.back());
    while (!a.empty() && (int)a.size() - 1 >= db) {
        int da = (int)a.size() - 1;
        ll coef = a[da] * ivl % P;
        int sh = da - db;
        q[sh] = coef;
        for (int i = 0; i <= db; i++) {
            ll t = a[sh + i] - coef * b[i] % P;
            t %= P; if (t < 0) t += P;
            a[sh + i] = t;
        }
        a.pop_back(); a = trim(a);
    }
    return trim(q);
}
static V pmulmod(const V &A, const V &B, const V &f) {
    if (A.empty() || B.empty()) return V();
    V C(A.size() + B.size() - 1, 0);
    for (size_t i = 0; i < A.size(); i++) if (A[i])
        for (size_t j = 0; j < B.size(); j++) {
            C[i + j] = (C[i + j] + A[i] * B[j]) % P;
        }
    return pmod(C, f);
}
static V ppowmod(V base, ll e, const V &f) {
    V r; r.push_back(1 % P);
    base = pmod(base, f);
    while (e > 0) {
        if (e & 1) r = pmulmod(r, base, f);
        e >>= 1;
        if (e) base = pmulmod(base, base, f);
    }
    return pmod(r, f);
}
static V pgcd(V a, V b) {
    a = trim(a); b = trim(b);
    while (!b.empty()) {
        b = monic(b);
        V r = pmod(a, b);
        a = b; b = r;
    }
    return monic(a);
}
static unsigned long long rngstate = 88172645463325252ULL;
static inline unsigned int rnd() {
    rngstate ^= rngstate << 13; rngstate ^= rngstate >> 7; rngstate ^= rngstate << 17;
    return (unsigned int)(rngstate >> 16);
}
static vector<ll> roots;
static void split(V h) {
    h = monic(trim(h));
    if (h.size() <= 1) return;
    if (h.size() == 2) { roots.push_back((P - h[0]) % P); return; }
    int deg = (int)h.size() - 1;
    while (true) {
        V u(deg);
        for (int i = 0; i < deg; i++) u[i] = (ll)(rnd() % (unsigned int)P);
        u = trim(u);
        if (u.empty()) continue;
        V w = ppowmod(u, (P - 1) / 2, h);
        if (w.empty()) { w.push_back(1 % P); } else { w[0] = (w[0] + P - 1) % P; w = trim(w); }
        if (w.empty()) continue;
        V t = pgcd(h, w);
        if ((int)t.size() >= 2 && (int)t.size() < (int)h.size()) {
            V q = pdiv_exact(h, t);
            split(t); split(q);
            return;
        }
    }
}
int main() {
    int n; ll p;
    if (scanf("%d %lld", &n, &p) != 2) return 0;
    P = p;
    V f(n + 1);
    for (int i = 0; i <= n; i++) scanf("%lld", &f[i]);
    f = trim(f);
    if (f.empty()) { printf("0\n"); return 0; }
    f = monic(f);
    if ((int)f.size() == 1) { printf("0\n"); return 0; }
    // h = gcd(f, x^p - x)
    V xp = ppowmod(V{0, 1 % P}, P, f);
    V x(V(2)); x[0] = 0; x[1] = 1 % P;
    // w = xp - x
    V w(xp);
    if (w.size() < 2) w.resize(2, 0);
    w[1] = (w[1] + P - 1) % P;
    w = trim(w);
    V g = pgcd(f, w);
    if ((int)g.size() <= 1) { printf("0\n"); return 0; }
    split(g);
    sort(roots.begin(), roots.end());
    roots.erase(unique(roots.begin(), roots.end()), roots.end());
    printf("%d\n", (int)roots.size());
    for (size_t i = 0; i < roots.size(); i++) printf(i ? " %lld" : "%lld", roots[i]);
    printf("\n");
    return 0;
}
