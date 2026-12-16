#include <bits/stdc++.h>
using namespace std;

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSZ, stdin); ipos = 0; if (ilen <= 0) return EOF; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c; do { c = gc(); } while (c <= ' ' && c != EOF);
    int s = 1; if (c == '-') { s = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * s;
}

int main() {
    int n = readInt(), m = readInt();
    vector<int> p(n + 1);
    long long totalP = 0;
    for (int i = 1; i <= n; i++) { p[i] = readInt(); totalP += p[i]; }

    vector<int> head(n + 1, -1);
    vector<int> to(2 * m), nxt(2 * m), W(m);
    for (int i = 0; i < m; i++) {
        int u = readInt(), v = readInt(), b = readInt();
        W[i] = b;
        to[2 * i] = v; nxt[2 * i] = head[u]; head[u] = 2 * i;
        to[2 * i + 1] = u; nxt[2 * i + 1] = head[v]; head[v] = 2 * i + 1;
    }

    vector<char> vis(n + 1, 0);
    vector<int> parity(n + 1, 0);
    vector<long long> beta(n + 1, 0);
    vector<int> q(n + 1);

    long long minSumQTotal = 0, maxSumQTotal = 0;

    for (int s = 1; s <= n; s++) {
        if (vis[s]) continue;
        int qh = 0, qt = 0;
        q[qt++] = s; vis[s] = 1; parity[s] = 0; beta[s] = 0;
        long long lo = LLONG_MIN / 4, hi = LLONG_MAX / 4;
        long long sumBeta[2] = {0, 0};
        long long cnt[2] = {0, 0};
        bool fixed = false;
        long long fixedT = 0;
        bool bad = false;
        while (qh < qt && !bad) {
            int u = q[qh++];
            int su = parity[u] == 0 ? 1 : -1;
            long long bu = beta[u];
            long long lu, hu;
            if (parity[u] == 0) { lu = -bu; hu = (long long)p[u] - bu; }
            else { lu = bu - p[u]; hu = bu; }
            if (lu > lo) lo = lu;
            if (hu < hi) hi = hu;
            if (lo > hi) { bad = true; break; }
            sumBeta[parity[u]] += bu;
            cnt[parity[u]]++;
            for (int a = head[u]; a != -1; a = nxt[a]) {
                int v = to[a];
                int e = a >> 1;
                long long b = W[e];
                if (!vis[v]) {
                    vis[v] = 1;
                    parity[v] = parity[u] ^ 1;
                    beta[v] = b - bu;
                    q[qt++] = v;
                } else if (parity[v] != parity[u]) {
                    if (bu + beta[v] != b) { bad = true; break; }
                } else {
                    // q_u + q_v = bu + bv + 2*su*t = b
                    long long num = (long long)su * (b - bu - beta[v]);
                    if (num % 2 != 0) { bad = true; break; }
                    long long t = num / 2;
                    if (!fixed) { fixed = true; fixedT = t; }
                    else if (fixedT != t) { bad = true; break; }
                }
            }
        }
        if (bad) { printf("NIE\n"); return 0; }
        long long coef = cnt[0] - cnt[1];
        long long base = sumBeta[0] + sumBeta[1];
        if (fixed) {
            if (fixedT < lo || fixedT > hi) { printf("NIE\n"); return 0; }
            long long sq = base + coef * fixedT;
            minSumQTotal += sq;
            maxSumQTotal += sq;
        } else {
            if (lo > hi) { printf("NIE\n"); return 0; }
            long long s1 = base + coef * lo;
            long long s2 = base + coef * hi;
            long long mn = min(s1, s2), mx = max(s1, s2);
            minSumQTotal += mn;
            maxSumQTotal += mx;
        }
    }
    printf("%lld %lld\n", totalP - maxSumQTotal, totalP - minSumQTotal);
    return 0;
}
