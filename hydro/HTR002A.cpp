#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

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
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) a[i] = readInt();
    int m2 = 2 * (n - 1);
    vector<int> head(n + 1, -1), to(m2), nxt(m2);
    int ec = 0;
    for (int i = 2; i <= n; i++) {
        int f = readInt();
        to[ec] = f; nxt[ec] = head[i]; head[i] = ec++;
        to[ec] = i; nxt[ec] = head[f]; head[f] = ec++;
    }
    vector<int> parent(n + 1, 0), depth(n + 1, 0), tin(n + 1, 0), tout(n + 1, 0), cur(n + 1, 0);
    vector<int> stk; stk.reserve(n);
    int timer = 0;
    depth[1] = 1;
    parent[1] = 0;
    tin[1] = ++timer;
    cur[1] = head[1];
    stk.push_back(1);
    int maxDepth = 1;
    while (!stk.empty()) {
        int u = stk.back();
        int &e = cur[u];
        while (e != -1 && to[e] == parent[u]) e = nxt[e];
        if (e == -1) {
            tout[u] = timer;
            stk.pop_back();
        } else {
            int v = to[e]; e = nxt[e];
            parent[v] = u;
            depth[v] = depth[u] + 1;
            if (depth[v] > maxDepth) maxDepth = depth[v];
            tin[v] = ++timer;
            cur[v] = head[v];
            stk.push_back(v);
        }
    }
    vector<int>().swap(head); vector<int>().swap(to); vector<int>().swap(nxt);
    vector<int>().swap(parent); vector<int>().swap(cur); vector<int>().swap(stk);

    vector<int> qx(m), qnext(m, -1), qans(m, 0), headQ(maxDepth + 1, -1);
    for (int i = 0; i < m; i++) {
        int x = readInt(), h = readInt();
        long long D = (long long)depth[x] + h;
        if (D > maxDepth) D = maxDepth;
        qx[i] = x;
        qnext[i] = headQ[(int)D];
        headQ[(int)D] = i;
    }
    vector<int> startD(maxDepth + 2, 0);
    for (int u = 1; u <= n; u++) startD[depth[u] + 1]++;
    for (int d = 1; d <= maxDepth + 1; d++) startD[d] += startD[d - 1];
    vector<int> pos = startD;
    vector<int> ord(n + 1);
    for (int u = 1; u <= n; u++) ord[++pos[depth[u]]] = u;

    vector<int> bit(n + 1, 0);
    auto bitAdd = [&](int idx, int val) { for (int i = idx; i <= n; i += i & -i) bit[i] ^= val; };
    auto bitSum = [&](int idx) { int s = 0; for (int i = idx; i > 0; i -= i & -i) s ^= bit[i]; return s; };
    for (int d = 1; d <= maxDepth; d++) {
        for (int idx = startD[d] + 1; idx <= startD[d + 1]; idx++) {
            int u = ord[idx];
            bitAdd(tin[u], a[u]);
        }
        for (int qi = headQ[d]; qi != -1; qi = qnext[qi]) {
            int x = qx[qi];
            qans[qi] = bitSum(tout[x]) ^ bitSum(tin[x] - 1);
        }
    }
    string out;
    out.reserve((size_t)m * 8);
    char buf[32];
    for (int i = 0; i < m; i++) {
        int v = qans[i];
        int len = snprintf(buf, sizeof(buf), "%d.%03d\n", v / 1000, v % 1000);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
