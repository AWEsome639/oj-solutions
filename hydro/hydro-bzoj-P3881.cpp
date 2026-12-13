#include <bits/stdc++.h>
using namespace std;

/* bzoj-P3881 [Coci2015] Divljak
 * Build an Aho-Corasick automaton over the n strings S_i. For every inserted
 * string P, add +1 on the union of the root-paths of all its prefix states in
 * the fail tree (achieved by point marks: +1 at each state, -1 at the LCA of
 * every two consecutive states in DFS order). A query for S_x asks for the
 * subtree sum of end(x) in the fail tree.
 * Everything is iterative: no recursion at all.
 */

static char *ib;
static long long ip, ilen;

static inline int readInt() {
    while (ip < ilen && (ib[ip] < '0' || ib[ip] > '9')) ++ip;
    int x = 0;
    while (ip < ilen && ib[ip] >= '0' && ib[ip] <= '9') {
        x = x * 10 + (ib[ip] - '0');
        ++ip;
    }
    return x;
}

static inline int readToken(const char **px, const char **py) { /* returns the length and the [begin,end) range */
    while (ip < ilen && (ib[ip] < 'a' || ib[ip] > 'z')) ++ip;
    const char *s = ib + ip;
    while (ip < ilen && ib[ip] >= 'a' && ib[ip] <= 'z') ++ip;
    *px = s;
    *py = ib + ip;
    return (int)(*py - s);
}

int main() {
    /* ---- read the whole stdin ---- */
    {
        size_t cap = 1 << 22, len = 0;
        ib = (char *)malloc(cap);
        for (;;) {
            if (len + (1 << 16) > cap) {
                cap *= 2;
                ib = (char *)realloc(ib, cap);
            }
            size_t r = fread(ib + len, 1, 1 << 16, stdin);
            len += r;
            if (r < (1 << 16)) break;
        }
        ilen = (long long)len;
    }
    if (ilen == 0) return 0;

    int n = readInt();

    /* first pass: record offsets of the n strings to bound the node count */
    vector<int> soff(n + 1);
    vector<int> slen(n);
    int totalLen = 0;
    for (int i = 0; i < n; ++i) {
        const char *a, *b;
        int L = readToken(&a, &b);
        soff[i] = (int)(a - ib);
        slen[i] = L;
        totalLen += L;
    }
    int nodesMax = totalLen + 2; /* node 0 is the root */

    int *ch = (int *)calloc((size_t)nodesMax * 26, sizeof(int));
    int *fail = (int *)calloc(nodesMax, sizeof(int));
    int *dep = (int *)calloc(nodesMax, sizeof(int));
    int *hd = (int *)calloc(nodesMax, sizeof(int));
    int *sz = (int *)calloc(nodesMax, sizeof(int));
    int *hv = (int *)malloc(nodesMax * sizeof(int));
    int *head = (int *)malloc(nodesMax * sizeof(int));
    int *nxt = (int *)malloc(nodesMax * sizeof(int));
    int *tin = (int *)calloc(nodesMax, sizeof(int));
    int *tout = (int *)calloc(nodesMax, sizeof(int));
    int *endc = (int *)malloc((n + 1) * sizeof(int));

    int cnt = 1; /* number of nodes, root included */
    for (int i = 1; i < nodesMax; ++i) hv[i] = -1, head[i] = -1;
    hv[0] = -1;
    head[0] = -1;

    /* ---- build the trie ---- */
    for (int i = 0; i < n; ++i) {
        const char *p = ib + soff[i];
        int L = slen[i];
        int u = 0;
        for (int k = 0; k < L; ++k) {
            int c = p[k] - 'a';
            int v = ch[(size_t)u * 26 + c];
            if (!v) {
                v = cnt++;
                ch[(size_t)u * 26 + c] = v;
            }
            u = v;
        }
        endc[i + 1] = u;
    }
    int N = cnt;

    /* ---- BFS: build fail links and fill the full transition table ---- */
    {
        vector<int> q;
        q.reserve(N);
        for (int c = 0; c < 26; ++c) {
            int v = ch[c];
            if (v) {
                fail[v] = 0;
                dep[v] = 1;
                q.push_back(v);
            } else {
                ch[c] = 0;
            }
        }
        for (size_t qi = 0; qi < q.size(); ++qi) {
            int u = q[qi];
            size_t base = (size_t)u * 26, fbase = (size_t)fail[u] * 26;
            for (int c = 0; c < 26; ++c) {
                int v = ch[base + c];
                if (v) {
                    int f = ch[fbase + c];
                    fail[v] = f;
                    dep[v] = dep[f] + 1;
                    q.push_back(v);
                } else {
                    ch[base + c] = ch[fbase + c];
                }
            }
        }
        /* ---- fail-tree child lists, subtree sizes, heavy child ---- */
        for (int v = 1; v < N; ++v) sz[v] = 1;
        sz[0] = 1;
        for (int v = 1; v < N; ++v) {
            int p = fail[v];
            nxt[v] = head[p];
            head[p] = v;
        }
        for (int qi = (int)q.size() - 1; qi >= 0; --qi) {
            int v = q[qi];
            int p = fail[v];
            sz[p] += sz[v];
            if (hv[p] == -1 || sz[v] > sz[hv[p]]) hv[p] = v;
        }
        /* ---- heavy-path heads (BFS order puts the parent first) ---- */
        hd[0] = 0;
        for (size_t qi = 0; qi < q.size(); ++qi) {
            int v = q[qi];
            int p = fail[v];
            hd[v] = (hv[p] == v) ? hd[p] : v;
        }
        /* ---- iterative DFS order (each subtree is a contiguous range) ---- */
        vector<int> stN((size_t)N + 1), stE((size_t)N + 1);
        int sp = 0, timer = 0;
        stN[0] = 0;
        stE[0] = head[0];
        tin[0] = ++timer;
        while (sp >= 0) {
            int e = stE[sp];
            if (e != -1) {
                stE[sp] = nxt[e];
                ++sp;
                stN[sp] = e;
                stE[sp] = head[e];
                tin[e] = ++timer;
            } else {
                tout[stN[sp]] = timer;
                --sp;
            }
        }
    }

    /* ---- BIT ---- */
    int *bit = (int *)calloc(N + 2, sizeof(int));
    int bitN = N + 1;
    struct Bit {
        int *t, n;
        void init(int *tt, int nn) { t = tt; n = nn; }
        inline void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
        inline int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    } bt;
    bt.init(bit, bitN);

    /* ---- LCA by heavy-light decomposition ---- */
    int *F = fail, *D = dep, *H = hd;
    auto lca = [&](int u, int v) -> int {
        while (H[u] != H[v]) {
            if (D[H[u]] > D[H[v]]) u = F[H[u]];
            else v = F[H[v]];
        }
        return D[u] < D[v] ? u : v;
    };

    /* ---- process the operations ---- */
    int qn = readInt();
    vector<int> st;
    st.reserve(1 << 12);
    string outbuf;
    outbuf.reserve(1 << 20);
    char tmp[16];
    for (int qi = 0; qi < qn; ++qi) {
        int t = readInt();
        if (t == 1) {
            const char *px, *py;
            int L = readToken(&px, &py);
            st.clear();
            int u = 0;
            for (int k = 0; k < L; ++k) {
                u = ch[(size_t)u * 26 + (px[k] - 'a')];
                st.push_back(u);
            }
            if (st.empty()) continue;
            sort(st.begin(), st.end(), [&](int a, int b) { return tin[a] < tin[b]; });
            for (size_t k = 0; k < st.size(); ++k) {
                bt.add(tin[st[k]], 1);
                if (k) bt.add(tin[lca(st[k - 1], st[k])], -1);
            }
        } else {
            int x = readInt();
            int u = endc[x];
            int s = bt.sum(tout[u]) - bt.sum(tin[u] - 1);
            int len = 0;
            if (s == 0) tmp[len++] = '0';
            else {
                char rev[12];
                int r = 0;
                while (s) { rev[r++] = (char)('0' + s % 10); s /= 10; }
                while (r) tmp[len++] = rev[--r];
            }
            tmp[len++] = '\n';
            outbuf.append(tmp, len);
            if (outbuf.size() > (1u << 16)) { fwrite(outbuf.data(), 1, outbuf.size(), stdout); outbuf.clear(); }
        }
    }
    if (!outbuf.empty()) fwrite(outbuf.data(), 1, outbuf.size(), stdout);
    return 0;
}
