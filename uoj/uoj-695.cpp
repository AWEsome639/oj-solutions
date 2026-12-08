// UOJ 695 【候选队互测2022】毛估估就行
// Key-point (max-degree deletion) + remainder BFS. Answer = min_t (d_t[x]+d_t[y]-1), exact for remainder.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std;

static const uint16_t INF16 = 60000;
static const int MAXN = 8000;
static const int MAXQ = 1000000;

static vector<char> g_in;
static char *IP = nullptr, *IE = nullptr;

static inline int readInt() {
    while (IP < IE && (*IP < '0' || *IP > '9')) ++IP;
    int x = 0;
    while (IP < IE && *IP >= '0' && *IP <= '9') { x = x * 10 + (*IP - '0'); ++IP; }
    return x;
}
static inline int hexVal(char c) { return c <= '9' ? (c - '0') : ((c | 32) - 'a' + 10); }

int main() {
    // ---- read all stdin ----
    {
        size_t cap = 1 << 22, len = 0;
        g_in.resize(cap);
        for (;;) {
            if (len + (1 << 20) > cap) { cap <<= 1; g_in.resize(cap); }
            size_t got = fread(g_in.data() + len, 1, cap - len, stdin);
            len += got;
            if (got == 0) break;
        }
        g_in.resize(len);
        IP = g_in.data(); IE = g_in.data() + len;
    }
    if (IP == IE) return 0;

    int n = readInt();
    int q = readInt();
    if (n < 2 || n > MAXN) abort();
    if (q < 1 || q > MAXQ) abort();

    char* gstart = IP;
    // ---- pass 1: degrees ----
    vector<int> deg0(n, 0);
    {
        char* p = IP;
        for (int i = 2; i <= n; ++i) {
            while (p < IE && !((*p >= '0' && *p <= '9') || (*p >= 'A' && *p <= 'F') || (*p >= 'a' && *p <= 'f'))) ++p;
            int j = 1;
            const int lim = i - 1;
            while (p < IE && ((*p >= '0' && *p <= '9') || (*p >= 'A' && *p <= 'F') || (*p >= 'a' && *p <= 'f'))) {
                int v = hexVal(*p);
                for (int b = 0; b < 4; ++b) {
                    int jj = j + b;
                    if (jj > lim) break;
                    if ((v >> b) & 1) { ++deg0[jj - 1]; ++deg0[i - 1]; }
                }
                j += 4;
                ++p;
            }
        }
        IP = p;
    }

    IP = gstart;
    // ---- CSR ----
    vector<long long> offLL(n + 1, 0);
    for (int i = 0; i < n; ++i) offLL[i + 1] = offLL[i] + deg0[i];
    if (offLL[n] > (long long)MAXN * (MAXN - 1)) abort();
    vector<int> off(n + 1);
    for (int i = 0; i <= n; ++i) off[i] = (int)offLL[i];
    vector<uint16_t> adj((size_t)off[n]);
    vector<int> pos(off.begin(), off.end() - 1);
    {
        char* p = IP;
        for (int i = 2; i <= n; ++i) {
            while (p < IE && !((*p >= '0' && *p <= '9') || (*p >= 'A' && *p <= 'F') || (*p >= 'a' && *p <= 'f'))) ++p;
            int j = 1;
            const int lim = i - 1;
            while (p < IE && ((*p >= '0' && *p <= '9') || (*p >= 'A' && *p <= 'F') || (*p >= 'a' && *p <= 'f'))) {
                int v = hexVal(*p);
                for (int b = 0; b < 4; ++b) {
                    int jj = j + b;
                    if (jj > lim) break;
                    if ((v >> b) & 1) {
                        int a = jj - 1, c = i - 1;
                        adj[pos[a]++] = (uint16_t)c;
                        adj[pos[c]++] = (uint16_t)a;
                    }
                }
                j += 4;
                ++p;
            }
        }
        IP = p;
    }

    // ---- choose B ----
    int B;
    {
        double x = (double)n * n * n / (double)q;
        B = (int)(1.2 * sqrt(x));
        if (B < 128) B = 128;
        if (B > 1200) B = 1200;
        if (B > n) B = n;
    }

    // ---- deletion phase ----
    vector<int> curDeg(deg0.begin(), deg0.end());
    vector<char> alive(n, 1);
    vector<uint16_t> kd((size_t)n * B, INF16);
    vector<uint16_t> dbuf(n);
    vector<int> que(n);
    int nk = 0;
    for (int t = 0; t < B; ++t) {
        int p = -1, best = -1;
        for (int v = 0; v < n; ++v) if (alive[v] && curDeg[v] > best) { best = curDeg[v]; p = v; }
        if (p < 0) break;
        // BFS from p in G[alive]
        std::fill(dbuf.begin(), dbuf.end(), INF16);
        int head = 0, tail = 0;
        dbuf[p] = 0; que[tail++] = p;
        while (head < tail) {
            int u = que[head++];
            uint16_t du = (uint16_t)(dbuf[u] + 1);
            for (int e = off[u]; e < off[u + 1]; ++e) {
                int v = adj[e];
                if (alive[v] && dbuf[v] > du) { dbuf[v] = du; que[tail++] = v; }
            }
        }
        for (int v = 0; v < n; ++v) kd[(size_t)v * B + t] = dbuf[v];
        // delete p then its alive neighbours
        alive[p] = 0;
        for (int e = off[p]; e < off[p + 1]; ++e) { int v = adj[e]; if (alive[v]) --curDeg[v]; }
        for (int e = off[p]; e < off[p + 1]; ++e) {
            int v = adj[e];
            if (!alive[v]) continue;
            alive[v] = 0;
            for (int e2 = off[v]; e2 < off[v + 1]; ++e2) { int w = adj[e2]; if (alive[w]) --curDeg[w]; }
        }
        ++nk;
    }

    // ---- remainder ----
    vector<int> rid(n, -1);
    int r = 0;
    for (int v = 0; v < n; ++v) if (alive[v]) rid[v] = r++;
    vector<uint16_t> distR;
    if (r > 0) {
        vector<int> rv(r), off2(r + 1, 0), fill2(r);
        for (int v = 0; v < n; ++v) if (alive[v]) rv[rid[v]] = v;
        for (int i = 0; i < r; ++i) off2[i + 1] = off2[i] + curDeg[rv[i]];
        vector<uint16_t> adj2((size_t)off2[r]);
        for (int i = 0; i < r; ++i) fill2[i] = off2[i];
        for (int i = 0; i < r; ++i) {
            int u = rv[i];
            for (int e = off[u]; e < off[u + 1]; ++e) {
                int v = adj[e];
                if (alive[v]) adj2[fill2[i]++] = (uint16_t)rid[v];
            }
        }
        // free big original CSR
        vector<int>().swap(off);
        vector<uint16_t>().swap(adj);
        vector<int>().swap(pos);
        vector<int>().swap(curDeg);
        distR.assign((size_t)r * (size_t)r, INF16);
        for (int s = 0; s < r; ++s) {
            uint16_t* row = &distR[(size_t)s * r];
            row[s] = 0;
            int head = 0, tail = 0;
            que[tail++] = s;
            while (head < tail) {
                int u = que[head++];
                uint16_t du = (uint16_t)(row[u] + 1);
                for (int e = off2[u]; e < off2[u + 1]; ++e) {
                    int v = adj2[e];
                    if (row[v] > du) { row[v] = du; que[tail++] = v; }
                }
            }
        }
    }

    // ---- queries ----
    vector<uint16_t> qx(q), qy(q);
    for (int i = 0; i < q; ++i) { qx[i] = (uint16_t)(readInt() - 1); qy[i] = (uint16_t)(readInt() - 1); }

    vector<char> out;
    out.reserve((size_t)q * 7 + 16);
    for (int i = 0; i < q; ++i) {
        int x = qx[i], y = qy[i];
        int ans;
        if (x == y) ans = 0;
        else {
            ans = 0x3FFFFFFF;
            {
                const uint16_t* a = &kd[(size_t)x * B];
                const uint16_t* b = &kd[(size_t)y * B];
                int m0 = 0x3FFFFFFF, m1 = 0x3FFFFFFF, m2 = 0x3FFFFFFF, m3 = 0x3FFFFFFF;
                int t = 0;
                for (; t + 3 < nk; t += 4) {
                    int s0 = (int)a[t] + (int)b[t];
                    int s1 = (int)a[t+1] + (int)b[t+1];
                    int s2 = (int)a[t+2] + (int)b[t+2];
                    int s3 = (int)a[t+3] + (int)b[t+3];
                    if (s0 < m0) m0 = s0;
                    if (s1 < m1) m1 = s1;
                    if (s2 < m2) m2 = s2;
                    if (s3 < m3) m3 = s3;
                }
                for (; t < nk; ++t) { int s0 = (int)a[t] + (int)b[t]; if (s0 < m0) m0 = s0; }
                ans = m0; if (m1 < ans) ans = m1; if (m2 < ans) ans = m2; if (m3 < ans) ans = m3;
                ans -= 1;
            }
            if (rid[x] >= 0 && rid[y] >= 0) {
                int s = distR[(size_t)rid[x] * r + rid[y]];
                if (s < ans) ans = s;
            }
            if (ans > 20000) { // must never happen on valid (connected) input
#ifdef STRICT_ABORT
                abort();
#else
                ans = 1;
#endif
            }
        }
        char tmp[12]; int len = 0;
        if (ans == 0) tmp[len++] = '0';
        else { char rev[12]; int rl = 0; int z = ans; while (z > 0) { rev[rl++] = (char)('0' + z % 10); z /= 10; } while (rl > 0) tmp[len++] = rev[--rl]; }
        tmp[len++] = '\n';
        out.insert(out.end(), tmp, tmp + len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
