// UOJ #617 【JOISC2021】保镖 (Bodyguard)  标准 IO + main，只读 stdin
// 第 2 版：算法/正确性路径与 uoj-617.cpp 完全一致，只重做「询问段的常数与访存」。
//
// 模型：(u,v) = (x+t, x-t)。保镖速度 |x'|<=1  <=>  u 不降、v 不升  <=>  uv 平面上的单调右下折线。
//   VIP A<B (斜率 +1)：水平段  v = A-T, u ∈ [A+T, A+T+2(B-A)]
//   VIP A>B (斜率 -1)：竖直段  u = A+T, v ∈ [A-T-2(A-B), A-T]
//   (C/2)*L 的收益；同一 (u,v) 重合的 VIP 只能带一个 => 逐点 max 包络；竖直端点也当层（伪层）。
// DP：G[k][j] = 从第 k 层(LV 降序)位置 UB[j] 出发的最大小费。
// 询问：ans = max( max_kk w[kk][j0]*Δ + G[kk][j0] ,  max_{列 j'>=j0} (F(v0)-F(LV[k])) + G[k][j'] )
//
// 本版的三个纯性能变换（都不改变计算出的数值）：
//   P1 每问 (b) 用「带权重」wband[k][c] 代替两次 F 二分：所有竖直端点都是层 => 一个层带
//      (LV[k], LV[k-1]) 内列包络是常数，故 F_c(v0)-F_c(LV[k]) = wband[k][c]*(v0-LV[k])。
//      同一条带也用于 DP 的 down 转移（vgap），省掉 L*C 次二分。
//   P2 (a) 的 kk 扫描只保留 w>0 的层：w=0 时值 = G[kk][j0] <= G[k][j0]（G 对 k 单调不增），
//      所以 {k} ∪ {kk>=k : w>0} 就是全部候选。候选按列预存成 CSR（k 降序），
//      访问从「跨行跨步大跳」变成「按列连续」，且候选数远小于 L。
//   P3 输出改手写缓冲（原来每问一次 printf）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <utility>
using namespace std;
typedef long long ll;

/* ---------------- fast input ---------------- */
static const size_t IBUF = 1u << 23;
static char ibuf[IBUF];
static size_t ipos = 0, ilen = 0;
static inline int rdc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, IBUF, stdin); ipos = 0; if (ilen == 0) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline ll rdll() {
    int c = rdc();
    while (c != '-' && (c < '0' || c > '9')) { if (c < 0) return 0; c = rdc(); }
    bool neg = false;
    if (c == '-') { neg = true; c = rdc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = rdc(); }
    return neg ? -x : x;
}
/* ---------------- fast output ---------------- */
static const size_t OBUF = 1u << 22;
static char obuf[OBUF];
static size_t opos = 0;
static inline void wnum(ll x) {
    if (opos + 32 > OBUF) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    if (x == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    char tmp[24]; int n = 0;
    if (x < 0) { obuf[opos++] = '-'; x = -x; }
    while (x) { tmp[n++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (n) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

struct HSeg { ll u1, u2; int d; };
struct VSeg { ll vb, vt; int d; };
struct Cand { int k; int w; ll g; };   // 一个「层 kk 上的直线 w*x+g」，按 kk 降序存

struct ColEnv {
    vector<ll> ep, pref;         // wseg[i] = weight on (ep[i], ep[i+1])
    vector<int> wseg;
    ll F(ll x) const {           // integral from -inf to x
        if (ep.empty() || x <= ep[0]) return 0;
        if (x >= ep.back()) return pref.back();
        int lo = 0, hi = (int)ep.size() - 1;
        while (lo < hi) { int mid = (lo + hi + 1) >> 1; if (ep[mid] <= x) lo = mid; else hi = mid - 1; }
        return pref[lo] + (ll)wseg[lo] * (x - ep[lo]);
    }
};

int main() {
    int N = (int)rdll();
    ll Q = rdll();
    if (N < 1 || N > 2800) { fprintf(stderr, "N out of range\n"); abort(); }
    if (Q < 1 || Q > 3000000LL) { fprintf(stderr, "Q out of range\n"); abort(); }

    vector<pair<ll, HSeg> > hs; hs.reserve(N);
    vector<pair<ll, VSeg> > vs; vs.reserve(N);
    for (int i = 0; i < N; i++) {
        ll T = rdll(), A = rdll(), B = rdll(), C = rdll();
        if (T < 1 || T > 1000000000LL || A < 1 || A > 1000000000LL || B < 1 || B > 1000000000LL
            || C < 1 || C > 1000000000LL || A == B || (C & 1)) { fprintf(stderr, "VIP out of range\n"); abort(); }
        int d = (int)(C / 2);
        if (A < B) {
            HSeg s; s.u1 = A + T; s.u2 = A + T + 2 * (B - A); s.d = d;
            hs.push_back(make_pair(A - T, s));
        } else {
            VSeg s; s.vt = A - T; s.vb = A - T - 2 * (A - B); s.d = d;
            vs.push_back(make_pair(A + T, s));
        }
    }

    /* levels: distinct v of horizontal segments  UNION  every vertical endpoint (pseudo-level). */
    sort(hs.begin(), hs.end(), [](const pair<ll, HSeg>& a, const pair<ll, HSeg>& b) { return a.first > b.first; });
    vector<ll> LV;
    for (size_t i = 0; i < hs.size(); i++) LV.push_back(hs[i].first);
    for (size_t i = 0; i < vs.size(); i++) { LV.push_back(vs[i].second.vt); LV.push_back(vs[i].second.vb); }
    sort(LV.begin(), LV.end(), [](ll a, ll b) { return a > b; });
    LV.erase(unique(LV.begin(), LV.end()), LV.end());
    int L = (int)LV.size();
    // real segment range per level (hs is sorted desc by v)
    vector<int> hsA(L, 0), hsB(L, 0);
    { size_t p = 0;
      for (int k = 0; k < L; k++) {
          while (p < hs.size() && hs[p].first > LV[k]) p++;
          hsA[k] = (int)p;
          size_t q = p; while (q < hs.size() && hs[q].first == LV[k]) q++;
          hsB[k] = (int)q;
      } }

    /* columns: distinct u of vertical segments, ascending */
    sort(vs.begin(), vs.end(), [](const pair<ll, VSeg>& a, const pair<ll, VSeg>& b) { return a.first < b.first; });
    vector<ll> CU; vector<int> CUs;
    for (size_t i = 0; i < vs.size(); i++)
        if (CU.empty() || vs[i].first != CU.back()) { CU.push_back(vs[i].first); CUs.push_back((int)i); }
    CUs.push_back((int)vs.size());
    int C = (int)CU.size();

    /* breakpoints */
    vector<ll> UB; UB.reserve((size_t)C + 2 * hs.size());
    for (int i = 0; i < C; i++) UB.push_back(CU[i]);
    for (size_t i = 0; i < hs.size(); i++) { UB.push_back(hs[i].second.u1); UB.push_back(hs[i].second.u2); }
    sort(UB.begin(), UB.end());
    UB.erase(unique(UB.begin(), UB.end()), UB.end());
    int M = (int)UB.size();
    if (M > 9000) { fprintf(stderr, "too many breakpoints\n"); abort(); }

    vector<int> colOf(M, -1), colpos(C, 0);
    { size_t p = 0; for (int j = 0; j < M; j++) { while (p < CU.size() && CU[p] < UB[j]) p++; if (p < CU.size() && CU[p] == UB[j]) { colOf[j] = (int)p; colpos[p] = j; } } }
    /* firstCol[j0] = 第一个列号 c 使 CU[c] >= UB[j0] */
    vector<int> firstCol(M + 1, C);
    { int c = C;
      for (int j = M; j >= 0; j--) {
          if (j < M) { while (c > 0 && CU[c - 1] >= UB[j]) c--; }
          firstCol[j < M ? j : M] = c;
      }
      firstCol[M] = C;
    }

    /* per-column vertical envelope (pointwise max d), prefix integral from -inf */
    vector<ColEnv> colEnv(C);
    {
        vector<ll> ep; vector<ll> pref;
        for (int c = 0; c < C; c++) {
            ep.clear();
            for (int i = CUs[c]; i < CUs[c + 1]; i++) { ep.push_back(vs[i].second.vb); ep.push_back(vs[i].second.vt); }
            sort(ep.begin(), ep.end()); ep.erase(unique(ep.begin(), ep.end()), ep.end());
            pref.assign(ep.size(), 0);
            vector<int> wseg(ep.empty() ? 0 : ep.size() - 1, 0);
            for (size_t i = 0; i + 1 < ep.size(); i++) {
                ll lo = ep[i], hi = ep[i + 1]; int best = 0;
                for (int t = CUs[c]; t < CUs[c + 1]; t++)
                    if (vs[t].second.vb <= lo && vs[t].second.vt >= hi && vs[t].second.d > best) best = vs[t].second.d;
                wseg[i] = best;
                pref[i + 1] = pref[i] + (ll)best * (hi - lo);
            }
            colEnv[c].ep = ep; colEnv[c].pref = pref; colEnv[c].wseg = wseg;
        }
    }

    /* ---- bandw[k][c]：层带 (LV[k], LV[k-1]) 上第 c 列的包络权重（k=0 时是 LV[0] 之上，恒 0）----
       所有竖直端点都在 LV 里，所以每个层带落在单个 ep 区间内 => 权重为常数。 */
    vector<int> bandw;
    if (L > 0 && C > 0) bandw.assign((size_t)L * (size_t)C, 0);
    if (L > 0 && C > 0) {
        for (int c = 0; c < C; c++) {
            const vector<ll>& ep = colEnv[c].ep; const vector<int>& ws = colEnv[c].wseg;
            for (size_t i = 0; i + 1 < ep.size(); i++) {
                int w = ws[i]; if (!w) continue;
                ll lo = ep[i], hi = ep[i + 1];
                int a = (int)(lower_bound(LV.begin(), LV.end(), hi, [](ll x, ll y) { return x > y; }) - LV.begin()); // idx(hi)
                int b = (int)(lower_bound(LV.begin(), LV.end(), lo, [](ll x, ll y) { return x > y; }) - LV.begin()); // idx(lo)
                for (int k = a + 1; k <= b; k++) bandw[(size_t)k * (size_t)C + c] = w;
            }
        }
    }

    /* w table: raw[k][j], j = 0..M */
    vector<int> wtab;
    if (L > 0) wtab.assign((size_t)L * (size_t)(M + 1), 0);
    vector<ll> G;                       // DP 表（行主序 k*M+j，供 (a) 的 G[k][j0] 基线与 CSR 构建）
    if (L > 0) G.assign((size_t)L * (size_t)M, 0);
    vector<ll> Gcol;                    // Gcol[k*C+c] = G[k][colpos[c]]（按列连续，(b) 用）
    if (L > 0 && C > 0) Gcol.assign((size_t)L * (size_t)C, 0);

    for (int k = L - 1; k >= 0; k--) {
        int s0 = hsA[k], s1 = hsB[k];
        vector<int> ord; ord.reserve(s1 - s0);
        for (int i = s0; i < s1; i++) ord.push_back(i);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return hs[a].second.u1 < hs[b].second.u1; });
        int* wrow = &wtab[(size_t)k * (size_t)(M + 1)];
        fill(wrow, wrow + (M + 1), 0);
        vector<pair<int, ll> > heap; heap.reserve(ord.size() + 1);
        size_t p = 0;
        for (int j = 1; j < M; j++) {
            ll lo = UB[j - 1];
            while (p < ord.size() && hs[ord[p]].second.u1 <= lo) {
                heap.push_back(make_pair(hs[ord[p]].second.d, hs[ord[p]].second.u2));
                push_heap(heap.begin(), heap.end());
                p++;
            }
            while (!heap.empty() && heap.front().second < UB[j]) { pop_heap(heap.begin(), heap.end()); heap.pop_back(); }
            wrow[j] = heap.empty() ? 0 : heap.front().first;
        }
        ll* Gk = &G[(size_t)k * (size_t)M];
        if (k == L - 1) {
            // 最底层：向右走 + 允许继续在列上下探（竖直 VIP 可以延伸到所有层之下）
            Gk[M - 1] = 0;
            for (int j = 0; j < M; j++) {
                int c = colOf[j];
                if (c >= 0) Gk[j] = colEnv[c].F(LV[L - 1]) - colEnv[c].F(-4000000000LL);
            }
            for (int j = M - 2; j >= 0; j--) {
                ll right = (ll)wrow[j + 1] * (UB[j + 1] - UB[j]) + Gk[j + 1];
                if (right > Gk[j]) Gk[j] = right;
            }
        } else {
            ll* Gk1 = &G[(size_t)(k + 1) * (size_t)M];
            ll vhi = LV[k], vlo = LV[k + 1], dh = vhi - vlo;
            const int* bw1 = (C > 0) ? &bandw[(size_t)(k + 1) * (size_t)C] : (const int*)0;
            Gk[M - 1] = Gk1[M - 1];
            for (int j = M - 1; j >= 0; j--) {
                ll down = Gk1[j];
                int c = colOf[j];
                if (c >= 0) { int w = bw1[c]; if (w) down += (ll)w * dh; }
                ll right = 0;
                if (j + 1 < M) right = (ll)wrow[j + 1] * (UB[j + 1] - UB[j]) + Gk[j + 1];
                Gk[j] = right > down ? right : down;
            }
        }
        if (C > 0) {
            const int* cofp = &colpos[0]; ll* gcr = &Gcol[(size_t)k * (size_t)C];
            for (int c = 0; c < C; c++) gcr[c] = Gk[cofp[c]];
        }
    }

    /* ---- P2: 每列只保留 w>0 的层（k 降序），CSR ---- */
    vector<Cand> cand; vector<int> cstart;
    if (L > 0) {
        cstart.assign((size_t)M + 1, 0);
        for (int k = 0; k < L; k++) {
            const int* wr = &wtab[(size_t)k * (size_t)(M + 1)];
            for (int j = 0; j < M; j++) if (wr[j] > 0) cstart[j + 1]++;
        }
        for (int j = 0; j < M; j++) cstart[j + 1] += cstart[j];
        size_t tot = (size_t)cstart[M];
        cand.resize(tot);
        vector<int> fp(cstart.begin(), cstart.end() - 1);
        for (int k = L - 1; k >= 0; k--) {
            const int* wr = &wtab[(size_t)k * (size_t)(M + 1)];
            const ll* gr = &G[(size_t)k * (size_t)M];
            for (int j = 0; j < M; j++) {
                int w = wr[j]; if (w > 0) { Cand& cd = cand[(size_t)fp[j]++]; cd.k = k; cd.w = w; cd.g = gr[j]; }
            }
        }
        vector<int>().swap(wtab);       // 候选表建好后不再需要 w 表（省 70MB）
    }

    /* ---- queries ---- */
    for (ll qi = 0; qi < Q; qi++) {
        ll P = rdll(), X = rdll();
        if (P < 1 || P > 1000000000LL || X < 1 || X > 1000000000LL) { fprintf(stderr, "query out of range\n"); abort(); }
        ll u0 = X + P, v0 = X - P;
        int j0 = (int)(lower_bound(UB.begin(), UB.end(), u0) - UB.begin());
        if (j0 >= M) { wnum(0); continue; }
        // k = first level (LV descending) with LV[k] <= v0
        int k;
        { int lo = 0, hi = L; while (lo < hi) { int mid = (lo + hi) >> 1; if (LV[mid] <= v0) hi = mid; else lo = mid + 1; } k = lo; }
        ll best = 0;
        ll delta = UB[j0] - u0;
        if (k < L) {
            /* (a) 先下潜到第 kk 层再沿层右行：只扫 w>0 的候选层（k 降序，kk<k 直接 break） */
            const ll* Gk = &G[(size_t)k * (size_t)M];
            ll bl = Gk[j0];
            if (bl > best) best = bl;
            int e = cstart[j0 + 1];
            for (int p = cstart[j0]; p < e; p++) {
                const Cand& cd = cand[(size_t)p];
                if (cd.k < k) break;
                ll val = (ll)cd.w * delta + cd.g;
                if (val > best) best = val;
            }
            /* (b) 先在 v0 白走到某列再下潜：F(v0)-F(LV[k]) = bandw[k][c]*v，v = v0-LV[k] */
            int c0 = firstCol[j0];
            if (c0 < C) {
                ll v = v0 - LV[k];
                const ll* gc = &Gcol[(size_t)k * (size_t)C];
                ll b0 = gc[c0];
                if (b0 > best) best = b0;
                if (v > 0) {
                    const int* bw = &bandw[(size_t)k * (size_t)C];
                    for (int c = c0; c < C; c++) {
                        int w = bw[c];
                        if (w) { ll val = (ll)w * v + gc[c]; if (val > best) best = val; }
                    }
                }
            }
        } else {
            // no level below v0: only straight descent at a column
            int c0 = firstCol[j0];
            for (int c = c0; c < C; c++) {
                ll val = colEnv[c].F(v0);
                if (val > best) best = val;
            }
        }
        wnum(best);
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
