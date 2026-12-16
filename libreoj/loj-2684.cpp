#include <bits/stdc++.h>
using namespace std;

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSZ, stdin); ipos = 0; if (ilen <= 0) return EOF; }
    return ibuf[ipos++];
}
static inline long long readLL() {
    int c; do { c = gc(); } while (c <= ' ' && c != EOF);
    int s = 1; if (c == '-') { s = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * s;
}

int main() {
    int n = (int)readLL(), m = (int)readLL();
    vector<long long> rem(n + 1);
    for (int i = 1; i <= n; i++) rem[i] = 2LL * readLL();

    vector<int> head(n + 1, -1), to(2 * m), nxt(2 * m);
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int u = (int)readLL(), v = (int)readLL();
        to[2 * i] = v; nxt[2 * i] = head[u]; head[u] = 2 * i;
        to[2 * i + 1] = u; nxt[2 * i + 1] = head[v]; head[v] = 2 * i + 1;
        deg[u]++; deg[v]++;
    }

    // Classify components: unique iff every component is a tree,
    // or is unicyclic and non-bipartite (an odd cycle).
    vector<int> color(n + 1, -1), queue_(n + 1);
    for (int s = 1; s <= n; s++) {
        if (color[s] != -1) continue;
        int qh = 0, qt = 0;
        queue_[qt++] = s; color[s] = 0;
        long long cv = 0, ce = 0;
        bool odd = false;
        while (qh < qt) {
            int u = queue_[qh++]; cv++;
            for (int a = head[u]; a != -1; a = nxt[a]) {
                ce++;
                int v = to[a];
                if (color[v] == -1) { color[v] = color[u] ^ 1; queue_[qt++] = v; }
                else if (color[v] == color[u]) odd = true;
            }
        }
        ce /= 2;
        bool okTree = (ce == cv - 1);
        bool okOdd = (ce == cv && odd);
        if (!okTree && !okOdd) { puts("0"); return 0; }
    }

    vector<long long> x(m, 0);
    vector<char> done(m, 0);
    // leaf peeling
    vector<int> iter = head;
    vector<char> peeled(n + 1, 0);
    int qh = 0, qt = 0;
    for (int i = 1; i <= n; i++) if (deg[i] == 1) queue_[qt++] = i;
    while (qh < qt) {
        int u = queue_[qh++];
        if (deg[u] != 1) continue;
        int a = iter[u];
        while (a != -1 && done[a >> 1]) a = nxt[a];
        iter[u] = a;
        if (a == -1) continue;
        int e = a >> 1, v = to[a];
        peeled[u] = 1;
        x[e] = rem[u];
        rem[v] -= x[e];
        done[e] = 1;
        deg[u] = 0; deg[v]--;
        if (deg[v] == 1) queue_[qt++] = v;
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] == 0 && !peeled[i]) {
            if (rem[i] != 0) { puts("0"); return 0; }
        }
    }
    // remaining components are odd cycles
    vector<char> visc(n + 1, 0);
    vector<int> verts, edges;
    for (int s = 1; s <= n; s++) {
        if (deg[s] == 0 || visc[s]) continue;
        verts.clear(); edges.clear();
        int cur = s, prevEdge = -1;
        do {
            visc[cur] = 1;
            verts.push_back(cur);
            int a = head[cur];
            while (a != -1 && (done[a >> 1] || (a >> 1) == prevEdge)) a = nxt[a];
            int e = a >> 1;
            edges.push_back(e);
            int nv = to[a];
            prevEdge = e; cur = nv;
        } while (cur != s);
        int L = (int)verts.size();
        long long num = 0;
        for (int i = 0; i < L; i++) {
            if (i == 0 || (i & 1)) num += rem[verts[i]]; else num -= rem[verts[i]];
        }
        long long y0 = num / 2;
        x[edges[0]] = y0;
        long long yprev = y0;
        for (int i = 1; i < L; i++) {
            long long yi = rem[verts[i]] - yprev;
            x[edges[i]] = yi;
            yprev = yi;
        }
    }
    string out;
    out.reserve((size_t)m * 12 + 16);
    for (int i = 0; i < m; i++) {
        long long v = x[i];
        if (v < 0) { out.push_back('-'); v = -v; }
        char buf[24]; int l = 0;
        if (v == 0) buf[l++] = '0';
        while (v > 0) { buf[l++] = char('0' + v % 10); v /= 10; }
        while (l--) out.push_back(buf[l]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
