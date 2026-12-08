// LOJ #3090 「BJOI2019」勘破神机
// m=2: F(n,k) = C(f2(n), k), f2(n) = Fib(n+1) = (a^(n+1)-b^(n+1))/sqrt(5)
// m=3: G(n,k) = C(f3(n), k), f3(2t) = c1*L^t + c2*M^t, f3(odd)=0
//      L=2+sqrt3, M=2-sqrt3, c1=(3+sqrt3)/6, c2=(3-sqrt3)/6
// C(x,k) 是 x 的 k 次多项式：C(x,k)=prod_{i=0}^{k-1}(x-i)/k!
// 展开 (A*lam^n+B*mu^n)^j，对 n 求等比数列和；sqrt5 / sqrt3 都非二次剩余，
// 在 F_p[sqrt(d)] 扩域里算（p=998244353, p=3 mod 5, p=5 mod 12）。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const ll MOD = 998244353;
static ll D = 5; // 扩域的 d：sqrt(d)

static ll pw(ll a, ll e) {
    a %= MOD;
    if (a < 0) a += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct E {
    ll u, v; // u + v*sqrt(D)
    E() : u(0), v(0) {}
    E(ll a, ll b) {
        u = a % MOD; if (u < 0) u += MOD;
        v = b % MOD; if (v < 0) v += MOD;
    }
};

static inline E eadd(E a, E b) {
    ll x = a.u + b.u; if (x >= MOD) x -= MOD;
    ll y = a.v + b.v; if (y >= MOD) y -= MOD;
    return E(x, y);
}
static inline E esub(E a, E b) {
    ll x = a.u - b.u; if (x < 0) x += MOD;
    ll y = a.v - b.v; if (y < 0) y += MOD;
    return E(x, y);
}
static inline E emul(E a, E b) {
    ll x = (a.u * b.u + D * (a.v * b.v % MOD)) % MOD;
    ll y = (a.u * b.v + a.v * b.u) % MOD;
    return E(x, y);
}
static inline E emulS(E a, ll s) { return E(a.u * s % MOD, a.v * s % MOD); }

static inline E einv(E a) {
    ll nrm = (a.u * a.u % MOD - D * (a.v * a.v % MOD) % MOD + MOD) % MOD;
    ll inv = pw(nrm, MOD - 2);
    return E(a.u * inv % MOD, (MOD - a.v * inv % MOD) % MOD);
}

static inline E epow(E a, ll e) {
    E r(1, 0);
    while (e > 0) {
        if (e & 1) r = emul(r, a);
        a = emul(a, a);
        e >>= 1;
    }
    return r;
}

static vector<ll> fact, invfact;

// 求 sum_{n=l}^{r} C(A*lam^n + B*mu^n, k)，允许 l>r（返回 0）
static E solveSum(ll l, ll r, int k, E A, E B, E lam, E mu) {
    if (l > r) return E(0, 0);
    ll len = r - l + 1;

    // Q(x) = prod_{i=0}^{k-1} (x - i)，qc[d] 为 x^d 系数
    vector<ll> qc(k + 1, 0);
    qc[0] = 1;
    for (int i = 0; i < k; i++) {
        for (int d = i + 1; d >= 1; d--) {
            qc[d] = (qc[d - 1] + (MOD - i) * qc[d]) % MOD;
        }
        qc[0] = (MOD - i) * qc[0] % MOD;
    }

    vector<E> Ap(k + 1), Bp(k + 1);
    Ap[0] = E(1, 0);
    Bp[0] = E(1, 0);
    for (int i = 1; i <= k; i++) {
        Ap[i] = emul(Ap[i - 1], A);
        Bp[i] = emul(Bp[i - 1], B);
    }

    // q_i = lam^i * mu^(j-i) = mu^j * ratio^i, ratio = lam/mu
    E ratio = emul(lam, einv(mu));
    E mulL = epow(mu, l);        // mu^l
    E mulR = epow(mu, r + 1);    // mu^(r+1)
    E ratL = epow(ratio, l);     // ratio^l
    E ratR = epow(ratio, r + 1); // ratio^(r+1)

    E total(0, 0);
    E muJ(1, 0), mL(1, 0), mR(1, 0);
    for (int j = 0; j <= k; j++) {
        if (j > 0) {
            muJ = emul(muJ, mu);
            mL = emul(mL, mulL);
            mR = emul(mR, mulR);
        }
        E q = muJ, qL = mL, qR = mR; // i=0
        E sj(0, 0);
        for (int i = 0; i <= j; i++) {
            ll c = fact[j] * invfact[i] % MOD * invfact[j - i] % MOD;
            E coef = emulS(emul(Ap[i], Bp[j - i]), c);
            E geo;
            if (q.u == 1 && q.v == 0) {
                geo = E(len % MOD, 0);
            } else {
                geo = emul(esub(qR, qL), einv(esub(q, E(1, 0))));
            }
            sj = eadd(sj, emul(coef, geo));
            q = emul(q, ratio);
            qL = emul(qL, ratL);
            qR = emul(qR, ratR);
        }
        if (qc[j] != 0) total = eadd(total, emulS(sj, qc[j]));
    }

    return emulS(total, invfact[k]);
}

int main() {
    int T = 0, m = 0;
    if (scanf("%d %d", &T, &m) != 2) return 0;

    vector<ll> L(T), R(T);
    vector<int> K(T);
    int maxK = 0;
    for (int i = 0; i < T; i++) {
        long long l = 0, r = 0;
        int k = 0;
        if (scanf("%lld %lld %d", &l, &r, &k) != 3) return 0;
        L[i] = l; R[i] = r; K[i] = k;
        if (k > maxK) maxK = k;
    }

    fact.assign(maxK + 2, 1);
    invfact.assign(maxK + 2, 1);
    for (int i = 1; i <= maxK + 1; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[maxK + 1] = pw(fact[maxK + 1], MOD - 2);
    for (int i = maxK + 1; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    E A, B, lam, mu;
    if (m == 2) {
        D = 5;
        ll inv2 = (MOD + 1) / 2;
        E alpha(inv2, inv2);        // (1+sqrt5)/2
        E beta(inv2, MOD - inv2);   // (1-sqrt5)/2
        E s(0, 1);                  // sqrt5
        E invs = einv(s);
        A = emul(alpha, invs);                 // alpha/sqrt5
        B = esub(E(0, 0), emul(beta, invs));   // -beta/sqrt5
        lam = alpha;
        mu = beta;
    } else {
        D = 3;
        ll inv6 = pw(6, MOD - 2);
        lam = E(2, 1);              // 2+sqrt3
        mu = E(2, MOD - 1);         // 2-sqrt3
        A = E(3 * inv6 % MOD, inv6);      // (3+sqrt3)/6
        B = E(3 * inv6 % MOD, MOD - inv6); // (3-sqrt3)/6
    }

    for (int i = 0; i < T; i++) {
        ll l = L[i], r = R[i];
        int k = K[i];
        E res;
        if (m == 2) {
            res = solveSum(l, r, k, A, B, lam, mu);
        } else {
            ll t0 = (l + 1) / 2; // ceil(l/2)
            ll t1 = r / 2;       // floor(r/2)
            res = solveSum(t0, t1, k, A, B, lam, mu);
        }
        ll ans = res.u * pw((r - l + 1) % MOD, MOD - 2) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
