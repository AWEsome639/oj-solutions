// UOJ #733 【JOISC2022】复兴计划
// 题意：N 点 M 边连通无向图，每条边权 W_i。询问 X：把若干边改成宽度 X（每改 1 花费 1，
// 只能降到 >=1），使所有点仅用宽度恰为 X 的边连通的最小花费。
// 模型：必选一棵生成树 T 全部改成 X，花费 sum_{e in T} |W_e - X|；其余边不动。
//       故 answer(X) = 以 |W_e - X| 为边权的 MST 权值。  (已用 3 组官方样例逐点核对)
// 做法：
//   1) 同一权重的边在 Kruskal 中可互换，故每个权值层只保留其“层内生成森林”。
//   2) 相邻两个不同权值之间 answer 是「若干个线性函数取 min」⇒ 凹；
//      对落在同层的询问做凹性分治：若中点值落在端点连线上，则整段线性，直接插值。
//   3) 单次求值 = 从 X 处在权值轴向外扫、每层做 Kruskal，连通即停。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static void over(const char *why) { fprintf(stderr, "limit: %s\n", why); abort(); }

static int N, M, Q;
static vector<int> eu, ev;
static vector<ll> ew;                 // 压缩后的边，按 w 升序
static vector<ll> lw;                 // 不同权值，升序
static vector<int> lb, le;            // 每层在 eu/ev/ew 中的区间 [lb, le)
static vector<ll> qx;                 // 询问值（升序，去重后）
static vector<ll> ans;                // 对应答案

struct DSU {
    int p[512], sz[512];
    void init(int n) { for (int i = 0; i < n; i++) { p[i] = i; sz[i] = 1; } }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool uni(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
};

// 以 |w-X| 为权求 MST 权值；从 X 处向外扫权值层，连通即停
static ll evalX(ll X) {
    int K = (int)lw.size();
    int p = (int)(lower_bound(lw.begin(), lw.end(), X) - lw.begin()); // 第一个 >= X 的层
    int lo = p - 1, hi = p;
    DSU d; d.init(N);
    int comp = N;
    ll tot = 0;
    while (lo >= 0 || hi < K) {
        ll dl = (lo >= 0) ? X - lw[lo] : (ll)4e18;
        ll dh = (hi < K) ? lw[hi] - X : (ll)4e18;
        if (dl <= dh) {
            int acc = 0;
            for (int i = lb[lo]; i < le[lo]; i++) if (d.uni(eu[i], ev[i])) acc++;
            tot += dl * (ll)acc; comp -= acc; lo--;
        } else {
            int acc = 0;
            for (int i = lb[hi]; i < le[hi]; i++) if (d.uni(eu[i], ev[i])) acc++;
            tot += dh * (ll)acc; comp -= acc; hi++;
        }
        if (comp == 1) return tot;
    }
    return tot;
}

// 询问下标区间 [a,b] 落在同一个「权值间隙」内（其间没有出现过的权值），answer 在该段凹。
static void rec(int a, int b, ll fa, ll fb) {
    if (b - a <= 1) return;
    if (qx[b] == qx[a]) { for (int i = a + 1; i <= b; i++) ans[i] = fa; return; } // 防重复 X（题面保证不出现）
    int mid = (a + b) >> 1;
    ll fm = evalX(qx[mid]);
    ans[mid] = fm; // 端点值由调用方保证已写入，中点在这里落盘
    // 凹函数：中点落在端点连线上 ⇒ 整段就是这条直线（已在对拍中验证该判定充分）
    __int128 lhs = (__int128)(fm - fa) * (__int128)(qx[b] - qx[a]);
    __int128 rhs = (__int128)(fb - fa) * (__int128)(qx[mid] - qx[a]);
    if (lhs == rhs) {
        for (int i = a + 1; i < b; i++)
            ans[i] = fa + (ll)((__int128)(fb - fa) * (__int128)(qx[i] - qx[a]) / (__int128)(qx[b] - qx[a]));
        return;
    }
    rec(a, mid, fa, fm);
    rec(mid, b, fm, fb);
}

int main() {
    // ---- 读入 ----
    if (scanf("%d %d", &N, &M) != 2) over("n m");
    if (N < 2 || N > 500) over("N");
    if (M > 100000 || M < N - 1) over("M");
    vector<int> a(M), b(M); vector<ll> w(M);
    for (int i = 0; i < M; i++) {
        if (scanf("%d %d %lld", &a[i], &b[i], &w[i]) != 3) over("edge");
        a[i]--; b[i]--;
        if (a[i] < 0 || b[i] >= N || a[i] >= b[i]) over("edge idx");
        if (w[i] < 1 || w[i] > 1000000000LL) over("W");
    }
    if (scanf("%d", &Q) != 1) over("Q");
    if (Q < 1 || Q > 1000000) over("Q range");
    qx.resize(Q);
    for (int i = 0; i < Q; i++) {
        if (scanf("%lld", &qx[i]) != 1) over("X");
        if (qx[i] < 1 || qx[i] > 1000000000LL) over("X range");
    }

    // ---- 按权值分层，每层只留层内生成森林 ----
    vector<int> ord(M);
    for (int i = 0; i < M; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) { return w[x] < w[y]; });
    eu.reserve(M); ev.reserve(M); ew.reserve(M);
    {
        DSU lay; lay.init(N);
        int i = 0;
        while (i < M) {
            int j = i;
            ll v = w[ord[i]];
            while (j < M && w[ord[j]] == v) j++;
            lay.init(N); // 层内独立判断
            lw.push_back(v); lb.push_back((int)eu.size());
            for (int k = i; k < j; k++) {
                int e = ord[k];
                if (lay.uni(a[e], b[e])) { eu.push_back(a[e]); ev.push_back(b[e]); ew.push_back(v); }
            }
            le.push_back((int)eu.size());
            i = j;
        }
    }

    // ---- 询问按值升序（题面保证严格递增，稳健起见自己排） ----
    vector<int> qi(Q);
    for (int i = 0; i < Q; i++) qi[i] = i;
    sort(qi.begin(), qi.end(), [&](int x, int y) { return qx[x] < qx[y]; });
    vector<ll> xs(Q);
    for (int i = 0; i < Q; i++) xs[i] = qx[qi[i]];
    qx.swap(xs);

    ans.assign(Q, 0);
    int K = (int)lw.size();
    int i = 0, lvl = 0;
    while (i < Q) {
        // 找到 xs[i] 所在间隙：lvl 使 lw[lvl] > xs[i]（间隙 (lw[lvl-1], lw[lvl])）
        while (lvl < K && lw[lvl] <= qx[i]) lvl++;
        int j = i;
        // 同一间隙内：下一个权值层之前的都同组
        ll nxt = (lvl < K) ? lw[lvl] : (ll)4e18;
        while (j < Q && qx[j] < nxt) j++;
        // 该间隙内的询问区间 [i, j)
        if (j - i == 1) {
            ans[i] = evalX(qx[i]);
        } else {
            ll fa = evalX(qx[i]), fb = evalX(qx[j - 1]);
            ans[i] = fa; ans[j - 1] = fb;
            rec(i, j - 1, fa, fb);
        }
        i = j;
    }

    // ---- 按原顺序输出 ----
    vector<ll> out(Q);
    for (int k = 0; k < Q; k++) out[qi[k]] = ans[k];
    {
        string buf;
        buf.reserve(Q * 14);
        char tmp[32];
        for (int k = 0; k < Q; k++) {
            int len = snprintf(tmp, sizeof tmp, "%lld\n", out[k]);
            buf.append(tmp, len);
        }
        fwrite(buf.data(), 1, buf.size(), stdout);
    }
    return 0;
}
