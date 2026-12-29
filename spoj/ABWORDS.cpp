#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

static const int MAXN = 1000;
static const int NW = (MAXN + 63) / 64;

struct Bits {
    ull w[NW];
    Bits() { memset(w, 0, sizeof(w)); }
    inline void resetAll() { memset(w, 0, sizeof(w)); }
    inline void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
    inline void reset(int i) { w[i >> 6] &= ~(1ULL << (i & 63)); }
    inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    inline bool empty() const {
        for (int i = 0; i < NW; i++) if (w[i]) return false;
        return true;
    }
    inline int count() const {
        int s = 0;
        for (int i = 0; i < NW; i++) s += __builtin_popcountll(w[i]);
        return s;
    }
    inline int first() const {
        for (int i = 0; i < NW; i++) if (w[i]) return i * 64 + __builtin_ctzll(w[i]);
        return -1;
    }
    inline Bits andWith(const Bits& o) const {
        Bits r;
        for (int i = 0; i < NW; i++) r.w[i] = w[i] & o.w[i];
        return r;
    }
    inline Bits andNot(const Bits& o) const {
        Bits r;
        for (int i = 0; i < NW; i++) r.w[i] = w[i] & ~o.w[i];
        return r;
    }
};

static inline ull mix64(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

struct VectorHash {
    size_t operator()(const vector<int>& v) const {
        ull h = 0x123456789abcdefULL;
        for (int x : v) h = mix64(h ^ ((ull)(unsigned)x + 0x9e3779b97f4a7c15ULL));
        return (size_t)h;
    }
};

struct Node {
    vector<int> ch;
    int type;
    int skey;
    vector<ull> pref;
};

struct Word {
    vector<Node> nodes;
    int cls;
    int skey;
};

static unordered_map<vector<int>, int, VectorHash> typeMap, strongMap;
static int typeCnt = 0, strongCnt = 0;

static int internType(const vector<int>& v) {
    auto it = typeMap.find(v);
    if (it != typeMap.end()) return it->second;
    int id = ++typeCnt;
    typeMap.emplace(v, id);
    return id;
}
static int internStrong(const vector<int>& v) {
    auto it = strongMap.find(v);
    if (it != strongMap.end()) return it->second;
    int id = ++strongCnt;
    strongMap.emplace(v, id);
    return id;
}

static inline ull typeWeight(int t) {
    return mix64((ull)(unsigned)t * 0x9e3779b97f4a7c15ULL + 0xabcdef123456789ULL);
}

static Word parseWord(const string& s) {
    Word w;
    w.nodes.emplace_back();
    vector<int> st;
    st.push_back(0);
    for (char c : s) {
        if (c == 'a') {
            int id = (int)w.nodes.size();
            w.nodes.emplace_back();
            w.nodes[st.back()].ch.push_back(id);
            st.push_back(id);
        } else {
            st.pop_back();
        }
    }
    int n = (int)w.nodes.size();
    for (int u = n - 1; u >= 0; --u) {
        vector<int> ts;
        ts.reserve(w.nodes[u].ch.size());
        for (int v : w.nodes[u].ch) ts.push_back(w.nodes[v].type);
        sort(ts.begin(), ts.end());
        w.nodes[u].type = internType(ts);
    }
    for (int u = n - 1; u >= 0; --u) {
        vector<int> cs = w.nodes[u].ch;
        if (cs.size() < 4) {
            stable_sort(cs.begin(), cs.end(), [&](int a, int b) {
                return w.nodes[a].type < w.nodes[b].type;
            });
        }
        vector<int> key;
        key.reserve(cs.size());
        for (int v : cs) key.push_back(w.nodes[v].skey);
        w.nodes[u].skey = internStrong(key);
    }
    for (int u = 0; u < n; ++u) {
        int k = (int)w.nodes[u].ch.size();
        w.nodes[u].pref.assign(k + 1, 0);
        for (int i = 0; i < k; ++i) {
            int v = w.nodes[u].ch[i];
            w.nodes[u].pref[i + 1] = w.nodes[u].pref[i] + typeWeight(w.nodes[v].type);
        }
    }
    w.cls = w.nodes[0].type;
    w.skey = w.nodes[0].skey;
    return w;
}

// ---------- exact similarity testing (memoized per pair) ----------
static const int MEMO_BITS = 21;
static const int MEMO_SIZE = 1 << MEMO_BITS;
static ull memoKey[MEMO_SIZE];
static unsigned char memoVal[MEMO_SIZE];
static vector<int> memoUsed;

static inline void memoReset() {
    for (int idx : memoUsed) memoKey[idx] = 0;
    memoUsed.clear();
}
static inline bool memoGet(ull key, bool& val) {
    int idx = (int)(mix64(key) & (MEMO_SIZE - 1));
    ull target = key + 1;
    while (memoKey[idx]) {
        if (memoKey[idx] == target) {
            val = memoVal[idx] != 0;
            return true;
        }
        idx = (idx + 1) & (MEMO_SIZE - 1);
    }
    return false;
}
static inline void memoPut(ull key, bool val) {
    int idx = (int)(mix64(key) & (MEMO_SIZE - 1));
    ull target = key + 1;
    while (memoKey[idx]) {
        if (memoKey[idx] == target) {
            memoVal[idx] = (unsigned char)val;
            return;
        }
        idx = (idx + 1) & (MEMO_SIZE - 1);
    }
    memoKey[idx] = target;
    memoVal[idx] = (unsigned char)val;
    memoUsed.push_back(idx);
}

static inline ull packState(int u, int v, int a, int b, int L) {
    return (((((ull)u << 7) | (ull)v) << 7 | (ull)a) << 7 | (ull)b) << 7 | (ull)L;
}

struct SimilarityChecker {
    const Word* A;
    const Word* B;

    bool node(int u, int v) {
        const Node& nu = A->nodes[u];
        const Node& nv = B->nodes[v];
        if (nu.type != nv.type) return false;
        int k = (int)nu.ch.size();
        if (k == 0) return true;
        ull key = packState(u, v, 0, 0, 127);
        bool val;
        if (memoGet(key, val)) return val;
        bool res;
        if (k == 1) res = node(nu.ch[0], nv.ch[0]);
        else res = seq(u, v, 0, 0, k);
        memoPut(key, res);
        return res;
    }

    bool seq(int u, int v, int a, int b, int L) {
        if (L == 1) {
            return node(A->nodes[u].ch[a], B->nodes[v].ch[b]);
        }
        ull key = packState(u, v, a, b, L);
        bool val;
        if (memoGet(key, val)) return val;
        const Node& nu = A->nodes[u];
        const Node& nv = B->nodes[v];
        if (nu.pref[a + L] - nu.pref[a] != nv.pref[b + L] - nv.pref[b]) {
            memoPut(key, false);
            return false;
        }
        bool res = false;
        ull baseA = nu.pref[a];
        ull baseB = nv.pref[b];
        for (int p = 1; p < L; ++p) {
            ull hx = nu.pref[a + p] - baseA;
            if (hx == nv.pref[b + p] - baseB) {
                if (seq(u, v, a, b, p) && seq(u, v, a + p, b + p, L - p)) {
                    res = true;
                    break;
                }
            }
            if (hx == nv.pref[b + L] - nv.pref[b + L - p]) {
                if (seq(u, v, a, b + L - p, p) && seq(u, v, a + p, b, L - p)) {
                    res = true;
                    break;
                }
            }
        }
        memoPut(key, res);
        return res;
    }

    bool check(const Word& wa, const Word& wb) {
        if (wa.cls != wb.cls) return false;
        A = &wa;
        B = &wb;
        memoReset();
        return node(0, 0);
    }
};

// ---------- maximum clique in H (non-similarity graph) ----------
struct MaxCliqueSolver {
    int n;
    const vector<Bits>* adj;
    int best;
    vector<vector<int>> ord, col;

    int greedyClique() {
        Bits P;
        for (int i = 0; i < n; ++i) P.set(i);
        int cnt = 0;
        while (!P.empty()) {
            int bv = -1, bd = -1;
            Bits cur = P;
            while (!cur.empty()) {
                int v = cur.first();
                cur.reset(v);
                int d = (P.andWith((*adj)[v])).count();
                if (d > bd) { bd = d; bv = v; }
            }
            cnt++;
            P = P.andWith((*adj)[bv]);
            P.reset(bv);
        }
        return cnt;
    }

    void expand(int depth, int sz, Bits P) {
        if (P.empty()) {
            if (sz > best) best = sz;
            return;
        }
        vector<int>& o = ord[depth];
        vector<int>& c = col[depth];
        o.clear(); c.clear();
        Bits rem = P;
        int color = 0;
        while (!rem.empty()) {
            color++;
            Bits avail = rem;
            while (!avail.empty()) {
                int v = avail.first();
                avail.reset(v);
                rem.reset(v);
                o.push_back(v);
                c.push_back(color);
                for (int k = 0; k < NW; ++k) avail.w[k] &= ~(*adj)[v].w[k];
            }
        }
        for (int i = (int)o.size() - 1; i >= 0; --i) {
            if (sz + c[i] <= best) return;
            int v = o[i];
            if (!P.test(v)) continue;
            Bits P2 = P.andWith((*adj)[v]);
            if (P2.empty()) {
                if (sz + 1 > best) best = sz + 1;
            } else {
                expand(depth + 1, sz + 1, P2);
            }
            P.reset(v);
        }
    }

    int solve(int n_, const vector<Bits>& adj_) {
        n = n_; adj = &adj_;
        if (n == 0) return 0;
        best = max(1, greedyClique());
        ord.assign(n + 1, vector<int>());
        col.assign(n + 1, vector<int>());
        for (int i = 0; i <= n; ++i) {
            ord[i].reserve(n);
            col[i].reserve(n);
        }
        Bits P;
        for (int i = 0; i < n; ++i) P.set(i);
        expand(0, 0, P);
        return best;
    }
};

// ---------- maximum independent set in G (used when G is sparse) ----------
struct MISGreedySolver {
    int n;
    const vector<Bits>* adj;
    int best;
    vector<vector<int>> dummy;

    int greedyMIS() {
        Bits P;
        for (int i = 0; i < n; ++i) P.set(i);
        int cnt = 0;
        while (!P.empty()) {
            // choose minimum degree vertex in G[P]
            int bv = -1, bd = INT_MAX;
            Bits cur = P;
            while (!cur.empty()) {
                int v = cur.first();
                cur.reset(v);
                int d = (P.andWith((*adj)[v])).count();
                if (d < bd) { bd = d; bv = v; if (d == 0) break; }
            }
            cnt++;
            P.reset(bv);
            P = P.andNot((*adj)[bv]);
        }
        return cnt;
    }

    int matchingUpperBound(Bits P) const {
        // greedy maximal matching: alpha(G[P]) <= |P| - matching_size
        int matched = 0;
        Bits q = P;
        while (!q.empty()) {
            int v = q.first();
            q.reset(v);
            Bits nb = q.andWith((*adj)[v]);
            if (!nb.empty()) {
                int u = nb.first();
                q.reset(u);
                matched++;
            }
        }
        return P.count() - matched;
    }

    void dfs(Bits P, int cur) {
        // reductions: isolated vertices and degree-1 vertices
        bool changed = true;
        while (changed && !P.empty()) {
            changed = false;
            int bv = -1, bd = INT_MAX;
            Bits scan = P;
            while (!scan.empty()) {
                int v = scan.first();
                scan.reset(v);
                int d = (P.andWith((*adj)[v])).count();
                if (d < bd) {
                    bd = d; bv = v;
                    if (d == 0) break;
                }
            }
            if (bd == 0) {
                P.reset(bv);
                cur++;
                changed = true;
                continue;
            }
            if (bd == 1) {
                Bits nb = P.andWith((*adj)[bv]);
                int u = nb.first();
                P.reset(bv);
                P.reset(u);
                cur++;
                changed = true;
                continue;
            }
        }
        if (cur > best) best = cur;
        if (P.empty()) return;
        if (cur + matchingUpperBound(P) <= best) return;

        int v = -1, md = -1;
        Bits scan = P;
        while (!scan.empty()) {
            int x = scan.first();
            scan.reset(x);
            int d = (P.andWith((*adj)[x])).count();
            if (d > md) { md = d; v = x; }
        }
        // include v
        Bits P1 = P;
        P1.reset(v);
        P1 = P1.andNot((*adj)[v]);
        dfs(P1, cur + 1);
        // exclude v
        Bits P2 = P;
        P2.reset(v);
        dfs(P2, cur);
    }

    int solve(int n_, const vector<Bits>& adj_) {
        n = n_; adj = &adj_;
        if (n == 0) return 0;
        best = greedyMIS();
        Bits P;
        for (int i = 0; i < n; ++i) P.set(i);
        dfs(P, 0);
        return best;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    SimilarityChecker checker;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        vector<string> raw(n);
        for (int i = 0; i < n; ++i) cin >> raw[i];

        typeMap.clear(); strongMap.clear();
        typeCnt = strongCnt = 0;
        vector<Word> ws;
        ws.reserve(n);
        for (int i = 0; i < n; ++i) ws.push_back(parseWord(raw[i]));

        // First split by isomorphism class; then merge words with the same
        // partial-strong-similarity key (each merged group contributes at
        // most one vertex to an independent set).
        map<int, vector<int>> classes;
        for (int i = 0; i < n; ++i) {
            classes[ws[i].cls].push_back(i);
        }
        int answer = 0;
        MaxCliqueSolver cliqueSolver;
        MISGreedySolver misSolver;
        for (auto& kv : classes) {
            const vector<int>& allIds = kv.second;
            vector<int> ids;
            ids.reserve(allIds.size());
            unordered_set<int> seenStrong;
            seenStrong.reserve(allIds.size() * 2);
            for (int id : allIds) {
                if (seenStrong.insert(ws[id].skey).second) ids.push_back(id);
            }
            int m = (int)ids.size();
            if (m == 1) {
                answer += 1;
                continue;
            }
            vector<Bits> adjG(m), adjH(m);
            long long simEdges = 0;
            for (int i = 0; i < m; ++i) {
                for (int j = i + 1; j < m; ++j) {
                    bool s = checker.check(ws[ids[i]], ws[ids[j]]);
                    if (s) {
                        adjG[i].set(j); adjG[j].set(i);
                        simEdges++;
                    } else {
                        adjH[i].set(j); adjH[j].set(i);
                    }
                }
            }
            long long total = 1LL * m * (m - 1) / 2;
            long long nonEdges = total - simEdges;
            if (simEdges == 0) {
                answer += m;
            } else if (nonEdges == 0) {
                answer += 1;
            } else if (nonEdges <= simEdges) {
                answer += cliqueSolver.solve(m, adjH);
            } else {
                answer += misSolver.solve(m, adjG);
            }
        }
        cout << answer << "\n";
        memoReset();
    }
    return 0;
}
