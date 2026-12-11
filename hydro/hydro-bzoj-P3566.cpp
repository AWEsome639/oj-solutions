#include <bits/stdc++.h>
using namespace std;

static const int BUFSZ = 1 << 23;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int rdInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int s = 1;
    if (c == '-') { s = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * s;
}

int main() {
    int n = rdInt();
    if (n <= 0) return 0;

    vector<int> head(n + 1, -1);
    int ecnt = 2 * (n - 1);
    vector<int> to(ecnt > 0 ? ecnt : 1), nxt(ecnt > 0 ? ecnt : 1);
    vector<double> pw(ecnt > 0 ? ecnt : 1, 0.0);
    int ec = 0;
    for (int i = 0; i < n - 1; ++i) {
        int a = rdInt(), b = rdInt(), p = rdInt();
        double pp = p / 100.0;
        to[ec] = b; pw[ec] = pp; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; pw[ec] = pp; nxt[ec] = head[b]; head[b] = ec++;
    }
    vector<double> q(n + 1, 0.0);
    for (int i = 1; i <= n; ++i) q[i] = rdInt() / 100.0;

    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    vector<double> wp(n + 1, 0.0);
    vector<int> st;
    st.reserve(n);
    st.push_back(1);
    par[1] = 0;
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        order.push_back(v);
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == par[v]) continue;
            par[u] = v;
            wp[u] = pw[e];
            st.push_back(u);
        }
    }

    vector<int> cnum(n + 1, 0);
    for (int u = 2; u <= n; ++u) ++cnum[par[u]];
    vector<int> cstart(n + 2, 0);
    for (int v = 1; v <= n; ++v) cstart[v + 1] = cstart[v] + cnum[v];
    int childCnt = (n > 1 ? n - 1 : 1);
    vector<int> child(childCnt, 0);
    vector<double> cw(childCnt, 0.0);
    {
        vector<int> ptr(cstart.begin(), cstart.end());
        for (int u = 2; u <= n; ++u) {
            int v = par[u];
            int idx = ptr[v]++;
            child[idx] = u;
            cw[idx] = wp[u];
        }
    }

    vector<double> down(n + 1, 1.0), up(n + 1, 1.0);
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        double pr = 1.0 - q[v];
        for (int j = cstart[v]; j < cstart[v + 1]; ++j)
            pr *= 1.0 - cw[j] * (1.0 - down[child[j]]);
        down[v] = pr;
    }

    int maxc = 0;
    for (int v = 1; v <= n; ++v) if (cnum[v] > maxc) maxc = cnum[v];
    vector<double> pref(maxc + 2, 1.0);
    up[1] = 1.0;
    for (int i = 0; i < n; ++i) {
        int v = order[i];
        int s = cstart[v], t = cstart[v + 1];
        int k = 0;
        double pr = 1.0;
        for (int j = s; j < t; ++j) {
            pref[k++] = pr;
            pr *= 1.0 - cw[j] * (1.0 - down[child[j]]);
        }
        double base = (1.0 - q[v]) * up[v];
        double suf = 1.0;
        for (int j = t - 1; j >= s; --j) {
            int u = child[j];
            double excl = base * pref[j - s] * suf;
            up[u] = 1.0 - cw[j] * (1.0 - excl);
            suf *= 1.0 - cw[j] * (1.0 - down[u]);
        }
    }

    double ans = 0.0;
    for (int v = 1; v <= n; ++v) ans += 1.0 - down[v] * up[v];
    printf("%.6f\n", ans);
    return 0;
}
