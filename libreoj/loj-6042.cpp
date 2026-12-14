#include <bits/stdc++.h>
using namespace std;

static int n;
static vector<int> head, nxt, to;
static int ec = 0;
static void addEdge(int u, int v) {
    to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    head.assign(n + 1, -1);
    to.resize(2 * (n - 1) + 2);
    nxt.resize(2 * (n - 1) + 2);
    for (int i = 1; i < n; ++i) {
        int u, v; scanf("%d %d", &u, &v);
        addEdge(u, v); addEdge(v, u);
    }
    vector<int> par(n + 1, 0), order; order.reserve(n);
    vector<int> st; st.reserve(n);
    st.push_back(1); par[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back(); order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e]; if (v == par[u]) continue;
            par[v] = u; st.push_back(v);
        }
    }
    vector<int> sz(n + 1, 1);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        if (par[u] > 0) sz[par[u]] += sz[u];
    }
    int rt = 1, best = n + 1;
    for (int u = 1; u <= n; ++u) {
        int mx = n - sz[u];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e]; if (v == par[u]) continue;
            if (sz[v] > mx) mx = sz[v];
        }
        if (mx < best) { best = mx; rt = u; }
    }
    // re-root at rt
    vector<int> par2(n + 1, 0), ord2; ord2.reserve(n);
    par2[rt] = -1;
    st.clear(); st.push_back(rt);
    while (!st.empty()) {
        int u = st.back(); st.pop_back(); ord2.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e]; if (v == par2[u]) continue;
            par2[v] = u; st.push_back(v);
        }
    }
    vector<int> sz2(n + 1, 1);
    for (int i = n - 1; i >= 0; --i) {
        int u = ord2[i];
        if (par2[u] > 0) sz2[par2[u]] += sz2[u];
    }
    vector<int> branch(n + 1, 0);
    for (size_t i = 0; i < ord2.size(); ++i) {
        int u = ord2[i];
        if (u == rt) branch[u] = 0;
        else if (par2[u] == rt) branch[u] = u;
        else branch[u] = branch[par2[u]];
    }
    vector<int> ch;
    for (int e = head[rt]; e != -1; e = nxt[e]) ch.push_back(to[e]);
    sort(ch.begin(), ch.end(), [&](int a, int b) { return sz2[a] > sz2[b]; });
    int limit = n / 2;
    int target = n - limit;
    int x = 0; long long sum_x = 0;
    vector<char> inS(n + 1, 0);
    while (x < (int)ch.size() && sum_x < target) {
        sum_x += sz2[ch[x]];
        inS[ch[x]] = 1;
        x++;
    }
    vector<int> ans(n + 1, 0);
    int min_cut_sz = (x > 0 ? sz2[ch[x - 1]] : 0);
    for (int i = 1; i <= n; ++i) {
        if (i == rt) { ans[i] = 0; continue; }
        if (x == 0) { ans[i] = 0; continue; }
        int b = branch[i];
        long long base = n - sum_x - sz2[i];
        if (inS[b]) {
            if (base + sz2[b] <= limit) ans[i] = x - 1; else ans[i] = x;
        } else {
            if (base + min_cut_sz <= limit) ans[i] = x - 1; else ans[i] = x;
        }
    }
    // fast output
    string out;
    out.reserve((size_t)n * 3);
    for (int i = 1; i <= n; ++i) {
        char buf[16]; int len = 0; int v = ans[i];
        if (v == 0) buf[len++] = '0';
        while (v > 0) { buf[len++] = char('0' + v % 10); v /= 10; }
        for (int k = len - 1; k >= 0; k--) out.push_back(buf[k]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
