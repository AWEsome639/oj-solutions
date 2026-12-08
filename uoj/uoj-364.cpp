// UOJ #364 【JOISC2017】Abduction 2
// 网格 H x W，东西向道路(行)i 指数 A_i，南北向道路(列)j 指数 B_j，全互不相同。
// 沿当前道路前进：遇到「另一条道路指数 > 当前道路指数」的第一个路口必须转弯；
// 否则直行；直行方向没路则停。开始时方向任选。求每个起点可走的最大距离。
// 关键：每次转弯都换到指数更大的道路 => 路径上道路指数严格递增 => 无环，可按 DAG 记忆化。
// 单次「找前方第一个更大的横交道路」用 max 线段树 O(log)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

enum { DIR_E = 0, DIR_W = 1, DIR_N = 2, DIR_S = 3 };

static int H, W, Q;
static vector<int> A, B; // 1-indexed

// ---------- 快速读入 ----------
static char *inbuf;
static size_t inpos, inlen;

static void readAll() {
    size_t cap = 1 << 22, sz = 0;
    inbuf = (char *)malloc(cap);
    for (;;) {
        if (sz + (1 << 20) > cap) {
            cap <<= 1;
            inbuf = (char *)realloc(inbuf, cap);
        }
        size_t rd = fread(inbuf + sz, 1, 1 << 20, stdin);
        sz += rd;
        if (rd == 0) break;
    }
    inlen = sz;
    inpos = 0;
}

static int readInt() {
    while (inpos < inlen && (inbuf[inpos] < '0' || inbuf[inpos] > '9')) inpos++;
    int x = 0;
    while (inpos < inlen && inbuf[inpos] >= '0' && inbuf[inpos] <= '9') {
        x = x * 10 + (inbuf[inpos] - '0');
        inpos++;
    }
    return x;
}

// ---------- max 线段树：区间内第一个/最后一个 值 > v 的下标 ----------
struct SegTree {
    int n;              // 叶子个数（补到 2 的幂）
    vector<int> t;

    void build(const vector<int> &a, int sz) {
        int p = 1;
        while (p < sz) p <<= 1;
        n = p;
        t.assign((size_t)2 * p, -1);
        for (int i = 1; i <= sz; i++) t[(size_t)p + i - 1] = a[(size_t)i];
        for (int i = p - 1; i >= 1; i--) t[(size_t)i] = max(t[(size_t)2 * i], t[(size_t)2 * i + 1]);
    }
    int firstGreater(int l, int r, int v) const {
        if (l > r) return -1;
        return fg(1, 1, n, l, r, v);
    }
    int lastGreater(int l, int r, int v) const {
        if (l > r) return -1;
        return lg(1, 1, n, l, r, v);
    }

private:
    int fg(int node, int nl, int nr, int ql, int qr, int v) const {
        if (nr < ql || qr < nl || t[(size_t)node] <= v) return -1;
        if (nl == nr) return nl;
        int mid = (nl + nr) >> 1;
        int res = fg(node << 1, nl, mid, ql, qr, v);
        if (res != -1) return res;
        return fg((node << 1) | 1, mid + 1, nr, ql, qr, v);
    }
    int lg(int node, int nl, int nr, int ql, int qr, int v) const {
        if (nr < ql || qr < nl || t[(size_t)node] <= v) return -1;
        if (nl == nr) return nl;
        int mid = (nl + nr) >> 1;
        int res = lg((node << 1) | 1, mid + 1, nr, ql, qr, v);
        if (res != -1) return res;
        return lg(node << 1, nl, mid, ql, qr, v);
    }
};

static SegTree segB; // over B，答「列」上的查询
static SegTree segA; // over A，答「行」上的查询

// ---------- 记忆化（(i,j,dir) -> 从该格沿 dir 出发还能走的最大距离）----------
struct Hasher {
    size_t operator()(ll x) const {
        x ^= (ll)((unsigned long long)x >> 33);
        x *= (ll)0xff51afd7ed558ccdULL;
        x ^= (ll)((unsigned long long)x >> 33);
        x *= (ll)0xc4ceb9fe1a85ec53ULL;
        x ^= (ll)((unsigned long long)x >> 33);
        return (size_t)x;
    }
};

// 开放寻址哈希表（比 unordered_map 快很多）
struct MemoMap {
    struct Slot {
        ll key;
        ll val;
    };
    vector<Slot> s;
    size_t mask, used;

    MemoMap() {
        size_t cap = 1 << 16;
        s.assign(cap, Slot{(ll)-1, 0});
        mask = cap - 1;
        used = 0;
    }
    void grow() {
        size_t cap = (mask + 1) << 1;
        vector<Slot> old;
        old.swap(s);
        s.assign(cap, Slot{(ll)-1, 0});
        mask = cap - 1;
        used = 0;
        Hasher h;
        for (size_t i = 0; i < old.size(); i++) {
            if (old[i].key >= 0) {
                size_t p = h(old[i].key) & mask;
                while (s[p].key >= 0) p = (p + 1) & mask;
                s[p] = old[i];
                used++;
            }
        }
    }
    void put(ll key, ll val) {
        if ((used + 1) * 10 >= (mask + 1) * 7) grow();
        Hasher h;
        size_t p = h(key) & mask;
        while (s[p].key >= 0 && s[p].key != key) p = (p + 1) & mask;
        if (s[p].key < 0) {
            s[p].key = key;
            used++;
        }
        s[p].val = val;
    }
    bool get(ll key, ll &out) const {
        Hasher h;
        size_t p = h(key) & mask;
        while (s[p].key >= 0) {
            if (s[p].key == key) {
                out = s[p].val;
                return true;
            }
            p = (p + 1) & mask;
        }
        return false;
    }
};

static MemoMap memo;

static inline ll keyOf(int i, int j, int dir) {
    return (((ll)(i - 1) * W + (j - 1)) << 2) | (ll)dir;
}

struct Frame {
    int i, j, dir, stage, t;
    ll d, r1;
};

static vector<Frame> stk;

// 一个 frame 在 (i,j) 沿 dir 出发，转弯点 t，转弯距离 d。
// 转弯后进入的两种状态：沿行 -> 列 t 的北/南；沿列 -> 行 t 的东/西。
static inline void childOf(const Frame &f, int which, int &ci, int &cj, int &cdir) {
    if (f.dir == DIR_E || f.dir == DIR_W) {
        ci = f.i;
        cj = f.t;
        cdir = (which == 0) ? DIR_N : DIR_S;
    } else {
        ci = f.t;
        cj = f.j;
        cdir = (which == 0) ? DIR_E : DIR_W;
    }
}

// 迭代式 DFS（DAG，深度可达 H+W，故不用递归）
static ll solveFrom(int si, int sj, int sdir) {
    stk.clear();
    Frame init;
    init.i = si;
    init.j = sj;
    init.dir = sdir;
    init.stage = 0;
    init.t = 0;
    init.d = 0;
    init.r1 = 0;
    stk.push_back(init);

    ll val = 0;
    bool carry = false;

    for (;;) {
        if (carry) {
            if (stk.empty()) return val;
            size_t pi = stk.size() - 1;
            if (stk[pi].stage == 1) {
                stk[pi].r1 = val;
                stk[pi].stage = 2;
                int ci, cj, cd;
                childOf(stk[pi], 1, ci, cj, cd);
                Frame nf;
                nf.i = ci;
                nf.j = cj;
                nf.dir = cd;
                nf.stage = 0;
                nf.t = 0;
                nf.d = 0;
                nf.r1 = 0;
                stk.push_back(nf);
                carry = false;
            } else {
                ll r1 = stk[pi].r1;
                ll res = stk[pi].d + (r1 > val ? r1 : val);
                memo.put(keyOf(stk[pi].i, stk[pi].j, stk[pi].dir), res);
                stk.pop_back();
                val = res;
            }
            continue;
        }

        size_t fi = stk.size() - 1;
        int i = stk[fi].i, j = stk[fi].j, dir = stk[fi].dir;
        ll k = keyOf(i, j, dir);
        ll got;
        if (memo.get(k, got)) {
            stk.pop_back();
            val = got;
            carry = true;
            continue;
        }

        int t;
        ll d;
        ll stopVal = -1;
        if (dir == DIR_E) {
            t = segB.firstGreater(j + 1, W, A[(size_t)i]);
            if (t < 0) stopVal = W - j;
            else d = (ll)t - j;
        } else if (dir == DIR_W) {
            t = segB.lastGreater(1, j - 1, A[(size_t)i]);
            if (t < 0) stopVal = j - 1;
            else d = (ll)j - t;
        } else if (dir == DIR_N) {
            t = segA.lastGreater(1, i - 1, B[(size_t)j]);
            if (t < 0) stopVal = i - 1;
            else d = (ll)i - t;
        } else {
            t = segA.firstGreater(i + 1, H, B[(size_t)j]);
            if (t < 0) stopVal = H - i;
            else d = (ll)t - i;
        }

        if (stopVal >= 0) {
            memo.put(k, stopVal);
            stk.pop_back();
            val = stopVal;
            carry = true;
            continue;
        }

        stk[fi].t = t;
        stk[fi].d = d;
        stk[fi].stage = 1;
        int ci, cj, cd;
        childOf(stk[fi], 0, ci, cj, cd);
        Frame nf;
        nf.i = ci;
        nf.j = cj;
        nf.dir = cd;
        nf.stage = 0;
        nf.t = 0;
        nf.d = 0;
        nf.r1 = 0;
        stk.push_back(nf);
    }
}

int main() {
    readAll();
    H = readInt();
    W = readInt();
    Q = readInt();
    A.assign((size_t)H + 1, 0);
    B.assign((size_t)W + 1, 0);
    for (int i = 1; i <= H; i++) A[(size_t)i] = readInt();
    for (int j = 1; j <= W; j++) B[(size_t)j] = readInt();

    segA.build(A, H);
    segB.build(B, W);
    stk.reserve(256);

    for (int q = 0; q < Q; q++) {
        int s = readInt(), t = readInt();
        ll best = 0;
        for (int d = 0; d < 4; d++) {
            ll r = solveFrom(s, t, d);
            if (r > best) best = r;
        }
        printf("%lld\n", best);
    }
    return 0;
}
