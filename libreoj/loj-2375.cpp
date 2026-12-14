#include <bits/stdc++.h>
using namespace std;

int H, W, K;          // H = long side, W = profile width (<= 6)
char g[24][8];

const int MAXL = 6;

struct State {
    unsigned char vert[6];      // plug label entering from above, per column
    unsigned char prevRow[6];   // type of previous row: 0 block, 1 path, 2 tower
    unsigned char curRow[6];    // type of current row, processed prefix
    unsigned char horiz;        // plug label entering from the left
    unsigned char leftType;     // type of the left neighbor
    unsigned char used;         // towers placed
    unsigned char done;         // S-T chain already closed
    unsigned char flag[MAXL+1]; // per label: bit1 = has S, bit2 = has T
};

struct Key {
    uint64_t a, b;
    bool operator==(const Key& o) const { return a == o.a && b == o.b; }
};

struct KeyHash {
    size_t operator()(const Key& k) const {
        uint64_t h = k.a;
        h ^= k.b + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        h = (h ^ (h >> 30)) * 0xbf58476d1ce4e5b9ULL;
        h = (h ^ (h >> 27)) * 0x94d049bb133111ebULL;
        h ^= h >> 31;
        return (size_t)h;
    }
};

static Key encode(const State& s) {
    Key k{0, 0};
    for (int j = 0; j < W; j++) k.a |= (uint64_t)s.vert[j] << (3*j);
    for (int j = 0; j < W; j++) k.a |= (uint64_t)s.prevRow[j] << (18 + 2*j);
    for (int j = 0; j < W; j++) k.a |= (uint64_t)s.curRow[j] << (30 + 2*j);
    k.b |= s.horiz;
    k.b |= (uint64_t)s.leftType << 3;
    k.b |= (uint64_t)s.used << 5;
    k.b |= (uint64_t)s.done << 9;
    for (int t = 1; t <= MAXL; t++)
        k.b |= (uint64_t)s.flag[t] << (10 + 2*(t-1));
    return k;
}

static State decode(const Key& k) {
    State s;
    memset(&s, 0, sizeof(s));
    for (int j = 0; j < W; j++) s.vert[j] = (k.a >> (3*j)) & 7;
    for (int j = 0; j < W; j++) s.prevRow[j] = (k.a >> (18 + 2*j)) & 3;
    for (int j = 0; j < W; j++) s.curRow[j] = (k.a >> (30 + 2*j)) & 3;
    s.horiz = k.b & 7;
    s.leftType = (k.b >> 3) & 3;
    s.used = (k.b >> 5) & 15;
    s.done = (k.b >> 9) & 1;
    for (int t = 1; t <= MAXL; t++)
        s.flag[t] = (k.b >> (10 + 2*(t-1))) & 3;
    return s;
}

static void canon(State& s) {
    int remap[MAXL+1] = {0};
    int nxt = 1;
    auto scan = [&](int x) { if (x && !remap[x]) remap[x] = nxt++; };
    for (int j = 0; j < W; j++) scan(s.vert[j]);
    scan(s.horiz);
    unsigned char nf[MAXL+1] = {0};
    for (int k = 1; k <= MAXL; k++) if (remap[k]) nf[remap[k]] = s.flag[k];
    for (int j = 0; j < W; j++) s.vert[j] = remap[s.vert[j]];
    s.horiz = remap[s.horiz];
    memcpy(s.flag, nf, sizeof(nf));
}

int main() {
    int n, m;
    if (scanf("%d %d %d", &n, &m, &K) != 3) return 0;
    static char orig[8][24];
    for (int i = 0; i < n; i++)
        if (scanf("%s", orig[i]) != 1) return 0;

    // normalize so W = min(n,m) is the profile width (<= 6)
    if (n < m) {
        H = m; W = n;  // transpose
        for (int r = 0; r < H; r++)
            for (int c = 0; c < W; c++)
                g[r][c] = orig[c][r];
    } else {
        H = n; W = m;
        for (int r = 0; r < H; r++)
            for (int c = 0; c < W; c++)
                g[r][c] = orig[r][c];
    }

    State init;
    memset(&init, 0, sizeof(init));
    unordered_map<Key, int, KeyHash> dp;
    dp[encode(init)] = 0;

    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            unordered_map<Key, int, KeyHash> ndp;
            ndp.reserve(dp.size() * 2 + 16);
            char ch = g[r][c];
            for (auto& kv : dp) {
                State s = decode(kv.first);
                int sc = kv.second;
                int a = s.vert[c];   // plug from above
                int l = s.horiz;    // plug from left

                auto addScore = [&](int t) {
                    int add = 0;
                    auto chk = [&](int nt) {
                        if ((t == 1 && nt == 2) || (t == 2 && nt == 1)) add++;
                    };
                    if (c > 0) chk(s.prevRow[c-1]);
                    chk(s.prevRow[c]);
                    if (c+1 < W) chk(s.prevRow[c+1]);
                    chk(s.leftType);
                    return add;
                };

                // ---- non-path cells: obstacle (0) or tower (2) ----
                int types[2], tcnt = 0;
                if (ch == '#') {
                    types[tcnt++] = 0;
                } else if (ch == '.') {
                    types[tcnt++] = 0;
                    if (s.used < K) types[tcnt++] = 2;
                }
                for (int ti = 0; ti < tcnt; ti++) {
                    int t = types[ti];
                    if (a || l) continue;  // a plug may not enter a non-path cell
                    State ns = s;
                    ns.vert[c] = 0;
                    ns.horiz = 0;
                    ns.curRow[c] = (unsigned char)t;
                    ns.leftType = (unsigned char)t;
                    if (t == 2) ns.used++;
                    int nsc = sc + addScore(t);
                    if (c == W-1) {
                        if (ns.horiz) continue;
                        memcpy(ns.prevRow, ns.curRow, W);
                        memset(ns.curRow, 0, W);
                        ns.leftType = 0;
                    }
                    canon(ns);
                    Key nk = encode(ns);
                    auto it = ndp.find(nk);
                    if (it == ndp.end()) ndp[nk] = nsc;
                    else if (nsc > it->second) it->second = nsc;
                }

                // ---- path cell ----
                if (ch != '#') {
                    if (s.done) continue;
                    int deg = (ch == 'S' || ch == 'T') ? 1 : 2;
                    int In[2], inc = 0;
                    if (a) In[inc++] = a;
                    if (l && l != a) In[inc++] = l;
                    if (a && l && a == l) continue;  // would close a loop
                    int e = 0;
                    for (int i = 0; i < inc; i++) e |= s.flag[In[i]];
                    if (ch == 'S') e |= 1;
                    if (ch == 'T') e |= 2;
                    if (inc > deg) continue;
                    int outc = deg - inc;
                    if (outc < 0 || outc > 2) continue;

                    for (int mask = 0; mask < 4; mask++) {
                        if (__builtin_popcount((unsigned)mask) != outc) continue;
                        State ns = s;
                        int lab;
                        if (inc > 0) {
                            lab = In[0];
                            for (int i = 1; i < inc; i++) {
                                int old = In[i];
                                for (int j = 0; j < W; j++)
                                    if (ns.vert[j] == old) ns.vert[j] = (unsigned char)lab;
                                if (ns.horiz == old) ns.horiz = (unsigned char)lab;
                                ns.flag[old] = 0;
                            }
                            ns.flag[lab] = (unsigned char)e;
                        } else {
                            bool usedLab[MAXL+1] = {false};
                            for (int j = 0; j < W; j++) usedLab[ns.vert[j]] = true;
                            usedLab[ns.horiz] = true;
                            lab = 1;
                            while (lab <= MAXL && usedLab[lab]) lab++;
                            if (lab > MAXL) continue;
                            ns.flag[lab] = (unsigned char)e;
                        }

                        if (outc == 0) {
                            ns.vert[c] = 0;
                            ns.horiz = 0;
                            int rem = 0;
                            for (int j = 0; j < W; j++)
                                if (ns.vert[j] == lab) rem++;
                            if (ns.horiz == lab) rem++;
                            if (rem == 0) {
                                if (e != 3) continue;  // dangling endpoint
                                ns.done = 1;
                                ns.flag[lab] = 0;
                            }
                        } else {
                            int d = (mask & 1) ? lab : 0;
                            int er = (mask & 2) ? lab : 0;
                            ns.vert[c] = (unsigned char)d;
                            ns.horiz = (unsigned char)er;
                        }

                        ns.curRow[c] = 1;
                        ns.leftType = 1;
                        int nsc = sc + addScore(1);
                        if (c == W-1) {
                            if (ns.horiz) continue;
                            memcpy(ns.prevRow, ns.curRow, W);
                            memset(ns.curRow, 0, W);
                            ns.leftType = 0;
                        }
                        canon(ns);
                        Key nk = encode(ns);
                        auto it = ndp.find(nk);
                        if (it == ndp.end()) ndp[nk] = nsc;
                        else if (nsc > it->second) it->second = nsc;
                    }
                }
            }
            dp.swap(ndp);
        }
    }

    int ans = 0;
    for (auto& kv : dp) {
        State s = decode(kv.first);
        if (!s.done) continue;
        bool ok = true;
        for (int j = 0; j < W; j++) if (s.vert[j]) ok = false;
        if (s.horiz) ok = false;
        if (ok) ans = max(ans, kv.second);
    }
    printf("%d\n", ans);
    return 0;
}
