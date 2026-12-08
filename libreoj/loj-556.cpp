// LOJ 556 「Antileaf's Round」咱们去烧菜吧
// 记 c[a]=大小 a 的物品种数, b>0 的物品产生分子因子 (1-x^{a(b+1)})，记 k[e]=此类因子个数。
// 答案 F(x) = prod_a (1-x^a)^{-c[a]} * prod_e (1-x^e)^{k[e]} = exp(G)，
// log F = sum_d x^d * ( sum_{a|d} c[a]*a - sum_{e|d} k[e]*e ) / d。
// 由 F' = G'F 得 n*f[n] = sum_{k=1..n} (k*G[k]) * f[n-k]，CDQ 分治 + NTT 求 exp。O(n log^2 n)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 998244353, G = 3;

int n;
vector<int> invn, gcoef, fval, sumv;

int pw(int a, int e) {
    ll r = 1, x = a;
    while (e > 0) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int>& a, bool inv) {
    int sz = (int)a.size();
    for (int i = 1, j = 0; i < sz; i++) {
        int b = sz >> 1;
        for (; j & b; b >>= 1) j ^= b;
        j ^= b;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= sz; len <<= 1) {
        int w = pw(G, (MOD - 1) / len);
        if (inv) w = pw(w, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < sz; i += len) {
            ll cur = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j], v = (int)(cur * a[i + j + half] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                cur = cur * w % MOD;
            }
        }
    }
    if (inv) {
        int iv = pw(sz, MOD - 2);
        for (auto& x : a) x = (int)((ll)x * iv % MOD);
    }
}

vector<int> multiply(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return vector<int>();
    int need = (int)a.size() + (int)b.size() - 1;
    if (min(a.size(), b.size()) <= 32) {
        vector<int> c(need, 0);
        for (size_t i = 0; i < a.size(); i++) {
            if (!a[i]) continue;
            ll ai = a[i];
            for (size_t j = 0; j < b.size(); j++) c[i + j] = (int)((c[i + j] + ai * b[j]) % MOD);
        }
        return c;
    }
    int sz = 1;
    while (sz < need) sz <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(sz);
    fb.resize(sz);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < sz; i++) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

void cdq(int l, int r) {
    if (l == r) {
        if (l == 0) fval[0] = 1;
        else fval[l] = (int)((ll)sumv[l] * invn[l] % MOD);
        return;
    }
    int mid = (l + r) >> 1;
    cdq(l, mid);
    vector<int> a(mid - l + 1), b(r - l + 1);
    for (int i = l; i <= mid; i++) a[i - l] = fval[i];
    for (int j = 0; j <= r - l; j++) b[j] = gcoef[j];  // gcoef[t] = t*G[t]
    vector<int> c = multiply(a, b);
    for (int j = mid + 1; j <= r; j++) {
        int idx = j - l;
        if (idx < (int)c.size()) {
            sumv[j] += c[idx];
            if (sumv[j] >= MOD) sumv[j] -= MOD;
        }
    }
    cdq(mid + 1, r);
}

int main() {
    int m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> cnt(n + 1, 0), kfac(n + 1, 0);
    for (int i = 0; i < m; i++) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        if (a > n) continue;
        cnt[(int)a]++;
        if (b > 0) {
            long long e = a * (b + 1);
            if (e <= n) kfac[(int)e]++;
        }
    }
    vector<int> tmp(n + 1, 0);
    for (int a = 1; a <= n; a++) {
        if (!cnt[a]) continue;
        ll w = (ll)cnt[a] * a % MOD;
        for (int j = a; j <= n; j += a) {
            tmp[j] = (int)((tmp[j] + w) % MOD);
        }
    }
    for (int e = 1; e <= n; e++) {
        if (!kfac[e]) continue;
        ll w = (ll)kfac[e] * e % MOD;
        for (int j = e; j <= n; j += e) {
            tmp[j] = (int)((tmp[j] - w + MOD) % MOD);
        }
    }
    vector<int> inv(n + 1, 1);
    for (int i = 2; i <= n; i++) inv[i] = (int)((ll)(MOD - MOD / i) * inv[MOD % i] % MOD);
    gcoef.assign(n + 1, 0);
    // G[d] = tmp[d]/d，而递推里用 d*G[d] = tmp[d] 直接取用
    for (int d = 1; d <= n; d++) gcoef[d] = tmp[d];
    invn.assign(n + 1, 1);
    for (int i = 1; i <= n; i++) invn[i] = inv[i];
    fval.assign(n + 1, 0);
    sumv.assign(n + 1, 0);
    cdq(0, n);
    for (int i = 1; i <= n; i++) printf("%d\n", fval[i]);
    return 0;
}
