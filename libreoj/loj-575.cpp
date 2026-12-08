// LOJ 575 「LibreOJ NOI Round #2」不等关系
// 设 B={s_i='<'}：容斥枚举 U={s_i='>'} 的子集 T，N(B∪T) = (n+1)! / prod(链长阶乘)（约束集是若干连续段，
// 每段 i 条限制合成链长 i+1，权 invfact[i+1]），符号 (-1)^{|T|}。
// 设 g[i]=前缀 i 合法且第 i 位是“空隙”（未选）的权和，e[i]=前缀 i 且第 i 位是某段末端的权和：
//   e[i] = P[i] * sum_{k<i} (g[k] P[k]) * invfact[i-k+1],  P[i]=prod_{j<=i} t_j (t_j=1 '<' / -1 '>')
//   g[i] = (s_i=='>') ? g[i-1]+e[i-1] : 0;  ans = (n+1)! (e[n]+g[n])
// 前缀卷积用 CDQ 分治 + NTT，O(n log^2 n)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 998244353, G = 3;

string s;
int n;
vector<int> invfact, Pfx, e_, g_, A, sumv;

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
        if (l == 0) {
            e_[0] = 0;
            g_[0] = 1;
            A[0] = 1;
        } else {
            e_[l] = (int)((ll)Pfx[l] * sumv[l] % MOD);
            if (s[l - 1] == '>') {
                int v = g_[l - 1] + e_[l - 1];
                if (v >= MOD) v -= MOD;
                g_[l] = v;
            } else {
                g_[l] = 0;
            }
            A[l] = (int)((ll)g_[l] * Pfx[l] % MOD);
        }
        return;
    }
    int mid = (l + r) >> 1;
    cdq(l, mid);
    vector<int> a(mid - l + 1), b(r - l + 1);
    for (int k = l; k <= mid; k++) a[k - l] = A[k];
    for (int j = 0; j <= r - l; j++) b[j] = invfact[j + 1];
    vector<int> c = multiply(a, b);
    for (int i = mid + 1; i <= r; i++) {
        int idx = i - l;
        if (idx < (int)c.size()) {
            sumv[i] += c[idx];
            if (sumv[i] >= MOD) sumv[i] -= MOD;
        }
    }
    cdq(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> s;
    n = (int)s.size();
    vector<int> fact(n + 3, 1);
    for (int i = 1; i <= n + 2; i++) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact.assign(n + 3, 1);
    invfact[n + 2] = pw(fact[n + 2], MOD - 2);
    for (int i = n + 2; i >= 1; i--) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);
    Pfx.assign(n + 1, 1);
    for (int i = 1; i <= n; i++)
        Pfx[i] = (s[i - 1] == '<') ? Pfx[i - 1] : (int)((MOD - Pfx[i - 1]) % MOD);
    e_.assign(n + 1, 0);
    g_.assign(n + 1, 0);
    A.assign(n + 1, 0);
    sumv.assign(n + 1, 0);
    cdq(0, n);
    int ans = (int)((ll)fact[n + 1] % MOD * ((e_[n] + g_[n]) % MOD) % MOD);
    printf("%d\n", ans);
    return 0;
}
