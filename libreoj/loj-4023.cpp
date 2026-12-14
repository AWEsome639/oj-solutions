#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, 1 << 20, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
inline int readInt() {
    int c = gc();
    while (c <= ' ' && c != -1) c = gc();
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int N = readInt(), K = readInt(), Q = readInt();
    vector<int> A(N + 1);
    for (int i = 1; i <= N; ++i) A[i] = readInt();
    vector<int> head(K + 1), indeg(K + 1);
    vector<int> to(N + 5), nxt(N + 5);
    auto feasible = [&](int x, int y) -> bool {
        // constraints for positions x..y: edges for i=x..y-1
        for (int i = 1; i <= K; ++i) { head[i] = -1; indeg[i] = 0; }
        int ec = 0;
        for (int i = x; i < y; ++i) {
            int u, v;
            if (((i - x) & 1) == 0) { u = A[i]; v = A[i + 1]; }
            else { u = A[i + 1]; v = A[i]; }
            if (u == v) return false;
            to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
            indeg[v]++;
        }
        static vector<int> que;
        que.resize(K);
        int qh = 0, qt = 0;
        for (int i = 1; i <= K; ++i) if (indeg[i] == 0) que[qt++] = i;
        while (qh < qt) {
            int u = que[qh++];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (--indeg[v] == 0) que[qt++] = v;
            }
        }
        return qt == K;
    };
    vector<int> maxEnd(N + 1);
    int y = 1;
    for (int x = 1; x <= N; ++x) {
        if (y < x) y = x;
        while (y + 1 <= N && feasible(x, y + 1)) ++y;
        maxEnd[x] = y;
    }
    string out;
    out.reserve((size_t)Q * 4);
    for (int i = 0; i < Q; ++i) {
        int x = readInt(), yy = readInt();
        if (yy <= maxEnd[x]) out += "YES\n";
        else out += "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
