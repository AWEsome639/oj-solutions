#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static int readInt() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    char c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    int m2 = 2 * (n - 1);
    vector<int> head(n + 1, -1), to(m2), nxt(m2);
    int ec = 0;
    auto addEdge = [&](int u, int v) { to[ec] = v; nxt[ec] = head[u]; head[u] = ec++; };
    for (int i = 0; i < n - 1; i++) {
        int x = readInt(), y = readInt();
        addEdge(x, y); addEdge(y, x);
    }
    vector<int> first(n + 1, -1), depth(n + 1, 0), parent(n + 1, 0), cur(n + 1);
    vector<int> euler; euler.reserve(2 * n - 1);
    vector<int> edep; edep.reserve(2 * n - 1);
    vector<int> stk; stk.reserve(n);
    parent[1] = 0; depth[1] = 0; first[1] = 0; cur[1] = head[1];
    euler.push_back(1); edep.push_back(0); stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back();
        int &e = cur[u];
        while (e != -1 && to[e] == parent[u]) e = nxt[e];
        if (e == -1) {
            stk.pop_back();
            if (!stk.empty()) {
                int p = stk.back();
                euler.push_back(p); edep.push_back(depth[p]);
            }
        } else {
            int v = to[e]; e = nxt[e];
            parent[v] = u; depth[v] = depth[u] + 1;
            first[v] = (int)euler.size();
            euler.push_back(v); edep.push_back(depth[v]);
            cur[v] = head[v]; stk.push_back(v);
        }
    }
    int L = (int)euler.size();
    const int B = 16;
    int nb = (L + B - 1) / B;
    vector<int> pref(L), suff(L), blockMin(nb);
    for (int b = 0; b < nb; b++) {
        int s = b * B, t = min(L, s + B) - 1;
        int p = s;
        for (int i = s; i <= t; i++) { if (edep[i] < edep[p]) p = i; pref[i] = p; }
        p = t;
        for (int i = t; i >= s; i--) { if (edep[i] < edep[p]) p = i; suff[i] = p; }
        blockMin[b] = pref[t];
    }
    int K = 1;
    while ((1 << K) <= nb) K++;
    vector<int> st((size_t)K * nb);
    for (int b = 0; b < nb; b++) st[b] = blockMin[b];
    for (int k = 1; k < K; k++) {
        int half = 1 << (k - 1), len = 1 << k;
        int* prev = &st[(size_t)(k - 1) * nb];
        int* curst = &st[(size_t)k * nb];
        for (int b = 0; b + len <= nb; b++) {
            int p1 = prev[b], p2 = prev[b + half];
            curst[b] = (edep[p1] <= edep[p2]) ? p1 : p2;
        }
    }
    auto lca = [&](int u, int v) {
        int l = first[u], r = first[v];
        if (l > r) swap(l, r);
        int bl = l >> 4, br = r >> 4;
        if (bl == br) {
            int best = l;
            for (int i = l + 1; i <= r; i++) if (edep[i] < edep[best]) best = i;
            return euler[best];
        }
        int best = suff[l];
        int p2 = pref[r];
        if (edep[p2] < edep[best]) best = p2;
        int Lb = bl + 1, Rb = br - 1;
        if (Lb <= Rb) {
            int len = Rb - Lb + 1;
            int k = 31 - __builtin_clz(len);
            int q1 = st[(size_t)k * nb + Lb];
            int q2 = st[(size_t)k * nb + Rb - (1 << k) + 1];
            if (edep[q1] < edep[best]) best = q1;
            if (edep[q2] < edep[best]) best = q2;
        }
        return euler[best];
    };
    auto dist = [&](int u, int v) {
        int w = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[w];
    };
    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<int> up((size_t)LOG * (n + 1));
    up[1] = 1;
    for (int v = 2; v <= n; v++) up[v] = parent[v];
    for (int k = 1; k < LOG; k++) {
        int* prev = &up[(size_t)(k - 1) * (n + 1)];
        int* curu = &up[(size_t)k * (n + 1)];
        for (int v = 1; v <= n; v++) curu[v] = prev[prev[v]];
    }
    auto climb = [&](int u, int steps) {
        for (int k = 0; steps; k++, steps >>= 1) {
            if (steps & 1) u = up[(size_t)k * (n + 1) + u];
        }
        return u;
    };
    auto kthOnPath = [&](int x, int y, int k) {
        int w = lca(x, y);
        int dx = depth[x] - depth[w];
        if (k <= dx) return climb(x, k);
        int D = depth[x] + depth[y] - 2 * depth[w];
        return climb(y, D - k);
    };

    int q = readInt();
    vector<int> pts, distX;
    string out;
    out.reserve((size_t)q * 8);
    char tmp[32];
    for (int qi = 0; qi < q; qi++) {
        int k = readInt();
        pts.resize(k);
        for (int i = 0; i < k; i++) pts[i] = readInt();
        if (k == 1) {
            int len = snprintf(tmp, sizeof(tmp), "%d 0\n", pts[0]);
            out.append(tmp, len);
            continue;
        }
        int a0 = pts[0];
        int x = a0, best = -1;
        for (int i = 0; i < k; i++) {
            int d = dist(a0, pts[i]);
            if (d > best) { best = d; x = pts[i]; }
        }
        distX.resize(k);
        int y = x; int D = -1;
        for (int i = 0; i < k; i++) {
            int d = dist(x, pts[i]);
            distX[i] = d;
            if (d > D) { D = d; y = pts[i]; }
        }
        if (D & 1) { out += "-1\n"; continue; }
        bool ok = true;
        for (int i = 0; i < k; i++) {
            int dy = dist(y, pts[i]);
            if (max(distX[i], dy) != D) { ok = false; break; }
        }
        if (!ok) { out += "-1\n"; continue; }
        int R = D >> 1;
        int m = kthOnPath(x, y, R);
        int len = snprintf(tmp, sizeof(tmp), "%d %d\n", m, R);
        out.append(tmp, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
