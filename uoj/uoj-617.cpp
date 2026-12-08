// UOJ #617 【JOISC2021】保镖 (Bodyguard)  标准 IO + main，只读 stdin
//
// 模型：(u,v) = (x+t, x-t)。保镖速度 |x'|<=1  <=>  u 不降、v 不升  <=>  uv 平面上的单调右下折线。
//   VIP A<B (斜率 +1)：水平段  v = A-T, u ∈ [A+T, A+T+2(B-A)]
//   VIP A>B (斜率 -1)：竖直段  u = A+T, v ∈ [A-T-2(A-B), A-T]
//   沿该段走 uv 长度 L 的小费 = (C/2)*L   （C 为偶数 => C/2 为整数）
//   同一 (u,v) 点重合的 VIP 只能带一个  =>  每条线上取逐点 max 的包络
// DP：G[k][j] = 从第 k 层(LV 降序)位置 UB[j] 出发的最大小费。
//       向下：descend at column >=> vgap + G[k+1][j]；向右：w*(UB[j+1]-UB[j]) + G[k][j+1]
// 询问：ans = max( max_kk w[kk][j0]*Δ + G[kk][j0] ,  max_{col j'>=j0} (F_c(v0)-F_c(LV[k])) + G[k][j'] )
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

struct HSeg { ll u1, u2; int d; };
struct VSeg { ll vb, vt; int d; };

struct ColEnv {
    vector<ll> ep, pref, wseg;   // wseg[i] = weight on (ep[i], ep[i+1])
    ll F(ll x) const {           // integral from -inf to x
        if (ep.empty() || x <= ep[0]) return 0;
        if (x >= ep.back()) return pref.back();
        int lo = 0, hi = (int)ep.size() - 1;
        while (lo < hi) { int mid = (lo + hi + 1) >> 1; if (ep[mid] <= x) lo = mid; else hi = mid - 1; }
        return pref[lo] + wseg[lo] * (x - ep[lo]);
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

    /* levels: distinct v of horizontal segments  UNION  every vertical endpoint (pseudo-level).
       pseudo-levels make the DP able to chain several vertical escorts at different columns
       (a free right move between them), which the plain "one column per gap" DP cannot do. */
    sort(hs.begin(), hs.end(), [](const pair<ll, HSeg>& a, const pair<ll, HSeg>& b) { return a.first > b.first; });
    vector<ll> LV;
    for (size_t i = 0; i < hs.size(); i++) LV.push_back(hs[i].first);
    for (size_t i = 0; i < vs.size(); i++) { LV.push_back(vs[i].second.vt); LV.push_back(vs[i].second.vb); }
    sort(LV.begin(), LV.end(), [](ll a, ll b) { return a > b; });
    LV.erase(unique(LV.begin(), LV.end()), LV.end());
    int L = (int)LV.size();
    // for each level: [LVs[k], LVs[k+1]) range in hs of horizontal segments sitting on this level
    vector<int> LVs(L + 1, 0);
    { size_t p = 0;
      for (int k = 0; k < L; k++) { LVs[k] = (int)p; while (p < hs.size() && hs[p].first > LV[k]) p++; }
      LVs[L] = (int)hs.size(); }
    // real segment range per level (hs is sorted desc by v, so level k owns hs[a..b) with v == LV[k])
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

    vector<int> colOf(M, -1);
    { size_t p = 0; for (int j = 0; j < M; j++) { while (p < CU.size() && CU[p] < UB[j]) p++; if (p < CU.size() && CU[p] == UB[j]) colOf[j] = (int)p; } }

    /* per-column vertical envelope (pointwise max d), prefix integral from -inf */
    vector<ColEnv> colEnv(C);
    {
        vector<ll> ep; vector<ll> pref;
        for (int c = 0; c < C; c++) {
            ep.clear();
            for (int i = CUs[c]; i < CUs[c + 1]; i++) { ep.push_back(vs[i].second.vb); ep.push_back(vs[i].second.vt); }
            sort(ep.begin(), ep.end()); ep.erase(unique(ep.begin(), ep.end()), ep.end());
            pref.assign(ep.size(), 0);
            vector<ll> wseg(ep.empty() ? 0 : ep.size() - 1, 0);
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

    /* w table: raw[k][j], j = 0..M   (interval (-inf,UB[0]), (UB[j-1],UB[j]), (UB[M-1],+inf)) */
    vector<int> wtab;
    if (L > 0) wtab.assign((size_t)L * (size_t)(M + 1), 0);

    /* DP table */
    vector<ll> G;
    if (L > 0) G.assign((size_t)L * (size_t)M, 0);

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
            ll vhi = LV[k], vlo = LV[k + 1];
            Gk[M - 1] = Gk1[M - 1];
            for (int j = M - 1; j >= 0; j--) {
                ll down = Gk1[j];
                int c = colOf[j];
                if (c >= 0) down += colEnv[c].F(vhi) - colEnv[c].F(vlo);
                ll right = 0;
                if (j + 1 < M) right = (ll)wrow[j + 1] * (UB[j + 1] - UB[j]) + Gk[j + 1];
                Gk[j] = right > down ? right : down;
            }
        }
    }

    /* queries */
    for (ll qi = 0; qi < Q; qi++) {
        ll P = rdll(), X = rdll();
        if (P < 1 || P > 1000000000LL || X < 1 || X > 1000000000LL) { fprintf(stderr, "query out of range\n"); abort(); }
        ll u0 = X + P, v0 = X - P;
        int j0 = (int)(lower_bound(UB.begin(), UB.end(), u0) - UB.begin());
        if (j0 >= M) { printf("%lld\n", 0LL); continue; }
        // k = first level (LV descending) with LV[k] <= v0
        int k;
        { int lo = 0, hi = L; while (lo < hi) { int mid = (lo + hi) >> 1; if (LV[mid] <= v0) hi = mid; else lo = mid + 1; } k = lo; }
        ll best = 0;
        ll delta = UB[j0] - u0;
        if (k < L) {
            for (int kk = k; kk < L; kk++) {
                ll val = (ll)wtab[(size_t)kk * (size_t)(M + 1) + j0] * delta + G[(size_t)kk * (size_t)M + j0];
                if (val > best) best = val;
            }
            // descend at a column j' >= j0 from v0 down to LV[k]
            ll vlo = LV[k];
            for (int j = j0; j < M; j++) {
                int c = colOf[j];
                if (c < 0) continue;
                ll val = (colEnv[c].F(v0) - colEnv[c].F(vlo)) + G[(size_t)k * (size_t)M + j];
                if (val > best) best = val;
            }
        } else {
            // no level below v0: only straight descent at a column
            for (int j = j0; j < M; j++) {
                int c = colOf[j];
                if (c < 0) continue;
                ll val = colEnv[c].F(v0);
                if (val > best) best = val;
            }
        }
        printf("%lld\n", best);
    }
    return 0;
}
