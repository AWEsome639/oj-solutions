#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

int n;
vector<ll> A, B, C;
vector<vector<int>> ch;
vector<int> parN, ord1, ord2;

inline lll prefixPos(ll b, ll c, ll x) { // sum_{t=1}^{x} (b + c*t), c>=0
    return (lll)b * x + (lll)c * x * (x + 1) / 2;
}
inline lll prefixNeg(ll b, ll cc, ll x) { // sum_{t=1}^{x} (b - cc*t), cc>0
    return (lll)b * x - (lll)cc * x * (x + 1) / 2;
}

// latest day d in [1,T] with sum_{x=d}^{T} max(b+x*c,1) >= a; returns 0 if none
inline ll deadline(int u, ll T) {
    ll b = B[u], c = C[u], a = A[u];
    if (c == 0) {
        ll need = (a + b - 1) / b;
        if (need > T) return 0;
        return T - need + 1;
    }
    if (c > 0) {
        lll ST = prefixPos(b, c, T);
        if (ST < a) return 0;
        lll R = ST - a;
        ll xmax = T - 1;
        long double Rd = (long double)R;
        long double Bc = (long double)(2.0L * b + c);
        long double D = Bc * Bc + 8.0L * (long double)c * Rd;
        long double est = 4.0L * Rd / (Bc + sqrtl(D));
        ll x;
        if (est <= 0) x = 0;
        else if (est >= (long double)xmax) x = xmax;
        else x = (ll)est;
        while (x > 0 && prefixPos(b, c, x) > R) x--;
        while (x < xmax && prefixPos(b, c, x + 1) <= R) x++;
        return x + 1;
    } else {
        ll cc = -c;
        ll xs0 = (b - 1) / cc;
        if (T <= xs0) {
            lll ST = prefixNeg(b, cc, T);
            if (ST < a) return 0;
            lll R = ST - a;
            ll xmax = T - 1;
            long double Rd = (long double)R;
            long double Bc = (long double)(2.0L * b - cc);
            long double D = Bc * Bc - 8.0L * (long double)cc * Rd;
            ll x;
            if (D < 0) x = xmax;
            else {
                long double est = 4.0L * Rd / (Bc + sqrtl(D));
                if (est <= 0) x = 0;
                else if (est >= (long double)xmax) x = xmax;
                else x = (ll)est;
            }
            while (x > 0 && prefixNeg(b, cc, x) > R) x--;
            while (x < xmax && prefixNeg(b, cc, x + 1) <= R) x++;
            return x + 1;
        } else {
            // T > xs0: terms from xs0+1..T are 1
            ll one = T - xs0;
            if (a <= one) return T - a + 1;
            lll Sxs = prefixNeg(b, cc, xs0);
            lll R = Sxs + one - a;
            if (R < 0) return 0;
            if (xs0 == 0) return 0; // shouldn't happen since a <= one handled
            ll xmax = xs0 - 1;
            long double Rd = (long double)R;
            long double Bc = (long double)(2.0L * b - cc);
            long double D = Bc * Bc - 8.0L * (long double)cc * Rd;
            ll x;
            if (D < 0) x = xmax;
            else {
                long double est = 4.0L * Rd / (Bc + sqrtl(D));
                if (est <= 0) x = 0;
                else if (est >= (long double)xmax) x = xmax;
                else x = (ll)est;
            }
            while (x > 0 && prefixNeg(b, cc, x) > R) x--;
            while (x < xmax && prefixNeg(b, cc, x + 1) <= R) x++;
            return x + 1;
        }
    }
}

bool check(ll T) {
    static vector<int> dl;
    dl.resize(n + 1);
    for (int u = 1; u <= n; u++) {
        ll d = deadline(u, T);
        if (d <= 0) return false;
        dl[u] = (int)d;
    }
    if ((int)ord1.size() != n) { ord1.resize(n); ord2.resize(n); }
    static int cnt[65536];
    for (int i = 0; i < n; i++) ord1[i] = i + 1;
    // radix sort ord1 by dl ascending (16 bits x 2)
    memset(cnt, 0, sizeof(cnt));
    for (int i = 0; i < n; i++) cnt[dl[ord1[i]] & 65535]++;
    int sum = 0;
    for (int b = 0; b < 65536; b++) { int t = cnt[b]; cnt[b] = sum; sum += t; }
    for (int i = 0; i < n; i++) { int u = ord1[i]; ord2[cnt[dl[u] & 65535]++] = u; }
    memset(cnt, 0, sizeof(cnt));
    for (int i = 0; i < n; i++) cnt[dl[ord2[i]] >> 16]++;
    sum = 0;
    for (int b = 0; b < 65536; b++) { int t = cnt[b]; cnt[b] = sum; sum += t; }
    for (int i = 0; i < n; i++) { int u = ord2[i]; ord1[cnt[dl[u] >> 16]++] = u; }
    static vector<char> vis;
    vis.assign(n + 1, 0);
    static vector<int> stk;
    stk.clear();
    int day = 0;
    for (int i = 0; i < n; i++) {
        int u = ord1[i];
        if (vis[u]) continue;
        stk.clear();
        int v = u;
        while (v && !vis[v]) {
            stk.push_back(v);
            vis[v] = 1;
            v = parN[v];
        }
        for (int j = (int)stk.size() - 1; j >= 0; j--) {
            int w = stk[j];
            day++;
            if (day > dl[w]) return false;
        }
    }
    return day == n;
}

int main() {
    freopen("tree.in", "r", stdin);
    freopen("tree.out", "w", stdout);
    if (scanf("%d", &n) != 1) return 0;
    A.resize(n + 1); B.resize(n + 1); C.resize(n + 1);
    ch.assign(n + 1, {});
    for (int i = 1; i <= n; i++) {
        scanf("%lld %lld %lld", &A[i], &B[i], &C[i]);
    }
    for (int i = 1; i < n; i++) {
        int u, v; if (scanf("%d %d", &u, &v) != 2) return 0;
        ch[u].push_back(v);
        ch[v].push_back(u);
    }
    vector<vector<int>> child(n + 1);
    parN.assign(n + 1, 0);
    vector<int>& par = parN;
    vector<int> st; st.reserve(n); st.push_back(1); par[1] = -1;
    for (size_t idx = 0; idx < st.size(); idx++) {
        int u = st[idx];
        for (size_t j = 0; j < ch[u].size(); j++) {
            int v = ch[u][j];
            if (par[v] == 0) { par[v] = u; child[u].push_back(v); st.push_back(v); }
        }
    }
    ch.swap(child);
    parN[1] = 0;
    ll lo = 1, hi = 1000000000LL;
    while (lo < hi) {
        ll mid = (lo + hi) >> 1;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
