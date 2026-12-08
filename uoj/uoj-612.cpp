// UOJ #612 【JOISC2021】饮食区  (standard IO, must have main)
//
// 模型：对每个商店 i，队列 = "覆盖 i 的所有加入事件按时间拼接" 之后砍掉前面 d_i 个顾客。
//   d_i = (覆盖 i 的加入总量) - (i 当前队列长度)
//   加入事件 [L,R] K : size += K           (区间加)
//   离开事件 [L,R] K : size = max(0,size-K) (区间加 -K 后 区间 chmax 0)
// => Segment Tree Beats (维护 mn,smn,cnt,add) 解决 size 与点查询。
// 询问 (A,B)：size_A < B => 0；否则 k = added_A - size_A + B，
//   再在"按商店扫描 + 时间维 Fenwick"上 lower_bound 找到第 k 个顾客所在的加入事件，
//   输出该事件的团体编号。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <cstdint>

using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

static int N, M, Q;

/* ---------------- Segment Tree Beats: range add / range chmax / point query ---------------- */
static int SZ;
static vector<ll> mn_, smn_, tag_;
static vector<int> cnt_;

static void buildTree(int v, int l, int r) {
    mn_[v] = 0; smn_[v] = INF; tag_[v] = 0; cnt_[v] = r - l + 1;
    if (l < r) { int m = (l + r) >> 1; buildTree(v << 1, l, m); buildTree(v << 1 | 1, m + 1, r); }
}

static inline void pull(int v) {
    int a = v << 1, b = v << 1 | 1;
    ll m = mn_[a] < mn_[b] ? mn_[a] : mn_[b];
    ll s = INF;
    if (mn_[a] > m) { if (mn_[a] < s) s = mn_[a]; }
    else { if (smn_[a] < s) s = smn_[a]; }
    if (mn_[b] > m) { if (mn_[b] < s) s = mn_[b]; }
    else { if (smn_[b] < s) s = smn_[b]; }
    mn_[v] = m; smn_[v] = s;
    cnt_[v] = (mn_[a] == m ? cnt_[a] : 0) + (mn_[b] == m ? cnt_[b] : 0);
}

static inline void applyAdd(int v, ll x) {
    mn_[v] += x;
    if (smn_[v] < INF) smn_[v] += x;
    tag_[v] += x;
}

static inline void pushdown(int v) {
    if (tag_[v]) { ll t = tag_[v]; tag_[v] = 0; applyAdd(v << 1, t); applyAdd(v << 1 | 1, t); }
    if (mn_[v << 1] < mn_[v]) mn_[v << 1] = mn_[v];
    if (mn_[v << 1 | 1] < mn_[v]) mn_[v << 1 | 1] = mn_[v];
}

static void rangeAdd(int v, int l, int r, int ql, int qr, ll x) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { applyAdd(v, x); return; }
    int m = (l + r) >> 1;
    pushdown(v);
    rangeAdd(v << 1, l, m, ql, qr, x);
    rangeAdd(v << 1 | 1, m + 1, r, ql, qr, x);
    pull(v);
}

static void rangeChmax(int v, int l, int r, int ql, int qr, ll x) {
    if (qr < l || r < ql) return;
    if (mn_[v] >= x) return;
    if (ql <= l && r <= qr && smn_[v] > x) { mn_[v] = x; return; }
    int m = (l + r) >> 1;
    pushdown(v);
    rangeChmax(v << 1, l, m, ql, qr, x);
    rangeChmax(v << 1 | 1, m + 1, r, ql, qr, x);
    pull(v);
}

static ll pointQuery(int v, int l, int r, int pos) {
    if (l == r) return mn_[v];
    int m = (l + r) >> 1;
    pushdown(v);
    return pos <= m ? pointQuery(v << 1, l, m, pos) : pointQuery(v << 1 | 1, m + 1, r, pos);
}

/* ---------------- Fenwick (int64) ---------------- */
struct BIT {
    vector<ll> t; int n;
    void init(int n_) { n = n_; t.assign(n + 2, 0); }
    void upd(int i, ll x) { if (i < 1) i = 1; for (; i <= n; i += i & -i) t[i] += x; }
    ll qry(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    // 最小 idx 使前缀和 >= k  (保证存在)
    int lowerBound(ll k) const {
        int pos = 0; ll cur = 0;
        int pw = 1; while ((pw << 1) <= n) pw <<= 1;
        for (int st = pw; st; st >>= 1) {
            int nx = pos + st;
            if (nx <= n && cur + t[nx] < k) { pos = nx; cur += t[nx]; }
        }
        return pos + 1;
    }
};

int main() {
    if (scanf("%d %d %d", &N, &M, &Q) != 3) return 0;

    vector<int> tA(Q + 1), tB(Q + 1), tC(Q + 1), tT(Q + 1);
    vector<ll> tK(Q + 1);

    // 加入事件序列（按时间顺序编号 1..T）
    vector<int> adL, adR, adC;
    vector<ll> adK;
    adL.reserve(Q + 1); adR.reserve(Q + 1); adC.reserve(Q + 1); adK.reserve(Q + 1);
    adL.push_back(0); adR.push_back(0); adC.push_back(0); adK.push_back(0);

    // Segment tree beats
    SZ = N;
    mn_.assign(4 * (N + 2), 0);
    smn_.assign(4 * (N + 2), INF);
    tag_.assign(4 * (N + 2), 0);
    cnt_.assign(4 * (N + 2), 0);
    buildTree(1, 1, N);

    BIT added; added.init(N + 1);

    // 询问（type 3）
    vector<int> qA, qB;      // 商店 / 位置 B
    vector<ll> qK;           // 需要的 k = added - size + B
    qA.push_back(0); qB.push_back(0); qK.push_back(0);

    for (int i = 1; i <= Q; i++) {
        int T; if (scanf("%d", &T) != 1) return 0;
        tT[i] = T;
        if (T == 1) {
            int L, R, C; ll K;
            scanf("%d %d %d %lld", &L, &R, &C, &K);
            tA[i] = L; tB[i] = R; tC[i] = C; tK[i] = K;
            adL.push_back(L); adR.push_back(R); adC.push_back(C); adK.push_back(K);
            rangeAdd(1, 1, N, L, R, K);
            added.upd(L, K);
            if (R + 1 <= N) added.upd(R + 1, -K);
        } else if (T == 2) {
            int L, R; ll K;
            scanf("%d %d %lld", &L, &R, &K);
            tA[i] = L; tB[i] = R; tK[i] = K;
            rangeAdd(1, 1, N, L, R, -K);
            rangeChmax(1, 1, N, L, R, 0);
        } else {
            int A; ll B;
            scanf("%d %lld", &A, &B);
            tA[i] = A; tK[i] = B;
            ll sz = pointQuery(1, 1, N, A);
            ll addv = added.qry(A);
            if (sz < B) { qA.push_back(A); qB.push_back(0); qK.push_back(-1); }  // -1 => 输出 0
            else {
                ll k = addv - sz + B;
                qA.push_back(A); qB.push_back(1); qK.push_back(k);
            }
        }
    }

    // 按商店 A 分组询问：链表桶
    int nq = (int)qA.size() - 1;
    vector<int> qHead(N + 2, -1), qNext(nq + 1, -1);
    for (int id = 1; id <= nq; id++) { qNext[id] = qHead[qA[id]]; qHead[qA[id]] = id; }

    // 加入事件按 L / R 分组
    int T = (int)adL.size() - 1;
    vector<int> headL(N + 2, -1), nextL(T + 1, -1), headR(N + 2, -1), nextR(T + 1, -1);
    for (int j = 1; j <= T; j++) {
        nextL[j] = headL[adL[j]]; headL[adL[j]] = j;
        nextR[j] = headR[adR[j]]; headR[adR[j]] = j;
    }

    vector<int> ans(nq + 1, 0);
    BIT tb; tb.init(T);

    for (int a = 1; a <= N; a++) {
        for (int j = headL[a]; j != -1; j = nextL[j]) tb.upd(j, adK[j]);
        if (a >= 2) for (int j = headR[a - 1]; j != -1; j = nextR[j]) tb.upd(j, -adK[j]);
        for (int id = qHead[a]; id != -1; id = qNext[id]) {
            if (qK[id] < 0) { ans[id] = 0; continue; }
            int m = tb.lowerBound(qK[id]);
            if (m < 1 || m > T) ans[id] = 0;
            else ans[id] = adC[m];
        }
    }

    // 按事件时间顺序输出
    int ptr = 1;
    char *obuf = (char *)malloc(1 << 22);
    size_t oi = 0;
    for (int i = 1; i <= Q; i++) {
        if (tT[i] != 3) continue;
        int v = ans[ptr++];
        // itoa
        if (v == 0) obuf[oi++] = '0';
        else {
            char tmp[16]; int tl = 0;
            while (v) { tmp[tl++] = char('0' + v % 10); v /= 10; }
            while (tl) obuf[oi++] = tmp[--tl];
        }
        obuf[oi++] = '\n';
    }
    fwrite(obuf, 1, oi, stdout);
    return 0;
}
