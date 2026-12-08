// Vijos P1679 陶陶玩红警
// ---------------------------------------------------------------
// 初始 1 座战车工厂、0 坦克。每秒二选一：
//   B: 造 1 座工厂（工厂 +1，坦克不变）
//   P: 所有工厂各产 1 辆坦克（坦克 += 当前工厂数）
// 第 time[i] 秒末遭 number[i] 辆进攻：坦克须 >= number[i]，然后扣掉该数量。
// 求第 final 秒末最多剩多少坦克；撑不住输出 twbzuobile。
//
// 等价形式：令 A(t) = 前 t 秒的总产量，S_i = 前 i 次进攻累计数量，
// 则「能顶住」<=> 对每个 i 有 A(time[i]) >= S_i，末态 = A(final) - S_n。
//
// 本文件两条支路：
//  ① final <= DP_LIMIT：精确支配 DP（可证明正确，O(final^2/4)）。
//  ② final 大：贪心 + 闭式跳跃，本文件把每次决策的「扫一遍未来进攻」全部换成
//     直线族区间最大值查询（分块凸包），复杂度 O(n log^2 n) 级别。
//
// 贪心（两条判据都可证）：
//   * 收益判据：把 (第 s 秒产坦克, s+1 秒建厂) 换成 (建厂, 产坦克) 使末产量 +1，
//     只让 A(s) 少 f。故最优解里每个「产->建」转折必须落在被卡住的进攻时刻，
//     或建厂已不划算 ⇒ 「只在划算时建厂」。
//   * 约束判据：建厂那秒不产坦克，故每次建厂前必须确认「建完之后靠剩余时间按最优
//     方式生产，仍能补上每一次未来进攻」（只看下一次不够）。
//
// 关键数学（都做过暴力验证）：
//   Mg(F,L) = max_{0<=c<=L}(L-c)(F+c) = (F>=L ? F*L : floor((F+L)^2/4)).
//   建厂段从 (t,f,A) 起连建 k 次后（第 k 次建在 t+k-1，检查同刻是否还追得上），
//   对进攻 j（u_j, S_j），令 L=u_j-t、F=f+k+1：
//     psi_j(k) = A + Mg(F, L-k) 关于 k 单调不增（far 段恒等、near 段递减），
//   所以「连建 K 次」只需验第 K-1 次，且谓词关于 K 单调 ⇒ 可二分。
//   而 far 段（u_j >= t+f+2K-1）的式子与 K 无关；near 段的式子是关于 (u_j,S_j) 的
//   直线在 x=F 处的值 ⇒ 两种情形都能归约成「直线族在某点的最大值」：
//     near: S_j - F*u_j             (x = F)
//     far : q_j - 2*c*u_j,  q_j=4S_j-u_j^2, c=f+1-t   (x = c)
//   于是用「块 + 超块」凸包做区间最大值 / 首个越界查询，n=1e5 下每次 O(log n)。
// ---------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;
typedef __int128 i128;

#ifndef DP_LIMIT
#define DP_LIMIT 6000
#endif

static int n;
static ll finalT;
// 合并同秒、去掉 final 之后、去掉被前面约束支配的进攻；u 与 S 都严格递增
static vector<pair<ll, i128> > need;

static void outNum(i128 v) {
    if (v < 0) v = 0;
    char buf[64];
    int len = 0;
    if (v == 0) { printf("0\n"); return; }
    while (v > 0) { buf[len++] = char('0' + (int)(v % 10)); v /= 10; }
    while (len--) putchar(buf[len]);
    putchar('\n');
}

// ------------------------------------------------------------------
// 小 final：精确支配 DP（这一支没动过，提交已 AC）
// ------------------------------------------------------------------
static void solveDp(i128 totalAttack) {
    vector<pair<ll, ll> > cur, nxt;
    cur.push_back(make_pair(1LL, 0LL));
    size_t ai = 0;
    i128 bigS = 0;
    for (ll t = 1; t <= finalT; t++) {
        nxt.clear();
        nxt.reserve(cur.size() * 2 + 4);
        for (size_t i = 0; i < cur.size(); i++) {
            ll f = cur[i].first, A = cur[i].second;
            nxt.push_back(make_pair(f + 1, A));
            nxt.push_back(make_pair(f, A + f));
        }
        while (ai < need.size() && need[ai].first < t) ai++;
        bool hasAtk = (ai < need.size() && need[ai].first == t);
        ll req = 0;
        if (hasAtk) {
            bigS = need[ai].second;
            if (bigS > (i128)finalT * finalT + 2) { printf("twbzuobile\n"); return; }
            req = (ll)bigS;
        }
        sort(nxt.begin(), nxt.end(),
             [](const pair<ll, ll>& a, const pair<ll, ll>& b) { return a.first > b.first; });
        cur.clear();
        ll bestA = -1;
        for (size_t i = 0; i < nxt.size(); i++) {
            ll f = nxt[i].first, A = nxt[i].second;
            if (hasAtk && A < req) continue;
            if (A > bestA) { cur.push_back(make_pair(f, A)); bestA = A; }
        }
        if (cur.empty()) { printf("twbzuobile\n"); return; }
        reverse(cur.begin(), cur.end());
        if (hasAtk) ai++;
    }
    ll best = -1;
    for (size_t i = 0; i < cur.size(); i++) best = max(best, cur[i].second);
    i128 ans = (i128)best - totalAttack;
    if (ans < 0) ans = 0;
    outNum(ans);
}

// ==================================================================
//  直线族上凸壳 + 区间最大值（块 64 / 超块 4096）
// ==================================================================
struct Line { ll m; i128 b; };          // y = m*x + b

struct Hull {
    vector<Line> h;                     // 斜率严格递减
    void build(const vector<Line>& v) { // v 的斜率必须严格递减
        h.clear();
        h.reserve(v.size());
        for (size_t i = 0; i < v.size(); i++) {
            const Line& c = v[i];
            while (h.size() >= 2) {
                const Line& a1 = h[h.size() - 2];
                const Line& a2 = h[h.size() - 1];
                // 交点 x12 >= x23 则 a2 无用
                if ((i128)(c.b - a2.b) * (a1.m - a2.m) >= (i128)(a2.b - a1.b) * (a2.m - c.m)) h.pop_back();
                else break;
            }
            h.push_back(c);
        }
    }
    i128 query(ll x) const {            // 上凸壳在 x 的最大值（值关于下标单峰）
        int lo = 0, hi = (int)h.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            i128 v1 = (i128)h[mid].m * x + h[mid].b;
            i128 v2 = (i128)h[mid + 1].m * x + h[mid + 1].b;
            if (v1 <= v2) lo = mid + 1; else hi = mid;
        }
        return (i128)h[lo].m * x + h[lo].b;
    }
};

static const int B = 64;                // 块大小
static const int SS = 4096;             // 超块大小
static vector<Line> farLine, nearLine;  // 下标即进攻编号
static vector<Hull> blkFar, blkNear, supFar, supNear;
static size_t nNeed;

static void buildHulls() {
    nNeed = need.size();
    farLine.resize(nNeed);
    nearLine.resize(nNeed);
    for (size_t i = 0; i < nNeed; i++) {
        ll u = need[i].first;
        i128 S = need[i].second;
        i128 q = 4 * S - (i128)u * u;
        farLine[i].m = -(ll)2 * u;
        farLine[i].b = q;
        nearLine[i].m = -u;
        nearLine[i].b = S;
    }
    size_t nb = (nNeed + B - 1) / B, ns = (nNeed + SS - 1) / SS;
    blkFar.assign(nb, Hull());  blkNear.assign(nb, Hull());
    supFar.assign(ns, Hull());  supNear.assign(ns, Hull());
    for (size_t b = 0; b < nb; b++) {
        size_t l = b * B, r = min(nNeed, l + (size_t)B);
        if (r - l != (size_t)B) break;          // 只给满块建壳，尾巴一律逐点
        vector<Line> vf(farLine.begin() + l, farLine.begin() + r);
        vector<Line> vn(nearLine.begin() + l, nearLine.begin() + r);
        blkFar[b].build(vf);  blkNear[b].build(vn);
    }
    for (size_t s = 0; s < ns; s++) {
        size_t l = s * SS, r = min(nNeed, l + (size_t)SS);
        if (r - l != (size_t)SS) break;
        vector<Line> vf(farLine.begin() + l, farLine.begin() + r);
        vector<Line> vn(nearLine.begin() + l, nearLine.begin() + r);
        supFar[s].build(vf);  supNear[s].build(vn);
    }
}

// 区间 [l,r) 上的最大值；which: 0=far, 1=near
static i128 rangeMax(size_t l, size_t r, ll x, int which) {
    // which == 0 -> far lines, 1 -> near lines
    const vector<Line>& ln = (which == 0) ? farLine : nearLine;
    const vector<Hull>& bh = (which == 0) ? blkFar : blkNear;
    const vector<Hull>& sh = (which == 0) ? supFar : supNear;
    i128 best = 0;
    bool first = true;
    size_t i = l;
    while (i < r) {
        i128 v;
        if (i % SS == 0 && i + SS <= r && i / SS < sh.size() && !sh[i / SS].h.empty()) {
            v = sh[i / SS].query(x);
            i += SS;
        } else if (i % B == 0 && i + B <= r && i / B < bh.size() && !bh[i / B].h.empty()) {
            v = bh[i / B].query(x);
            i += B;
        } else {
            v = (i128)ln[i].m * x + ln[i].b;
            i++;
        }
        if (first || v > best) { best = v; first = false; }
    }
    return best;
}

// 区间 [l,r) 里第一个 value > thr 的下标，没有返回 r
static size_t firstAbove(size_t l, size_t r, ll x, i128 thr, int which) {
    const vector<Line>& ln = (which == 0) ? farLine : nearLine;
    const vector<Hull>& bh = (which == 0) ? blkFar : blkNear;
    const vector<Hull>& sh = (which == 0) ? supFar : supNear;
    size_t i = l;
    while (i < r) {
        if (i % SS == 0 && i + SS <= r && i / SS < sh.size() && !sh[i / SS].h.empty()) {
            if (sh[i / SS].query(x) > thr) {
                for (size_t j = i; j < i + SS; j++) {
                    if ((i128)ln[j].m * x + ln[j].b > thr) return j;
                }
                i += SS;                        // 理论上不会走到
            } else i += SS;
        } else if (i % B == 0 && i + B <= r && i / B < bh.size() && !bh[i / B].h.empty()) {
            if (bh[i / B].query(x) > thr) {
                for (size_t j = i; j < i + B; j++) {
                    if ((i128)ln[j].m * x + ln[j].b > thr) return j;
                }
                i += B;
            } else i += B;
        } else {
            if ((i128)ln[i].m * x + ln[i].b > thr) return i;
            i++;
        }
    }
    return r;
}

// ------------------------------------------------------------------
// 大 final：贪心 + 闭式/结构跳跃
// ------------------------------------------------------------------
static bool solveGreedy(i128& out) {
    buildHulls();
    const size_t N = nNeed;
    i128 A = 0;
    ll f = 1, t = 1;
    size_t di = 0, dskip = 0;
    while (t <= finalT) {
        while (di < N && need[di].first < t) di++;
        while (dskip < N && need[dskip].second <= A) dskip++;
        size_t lo = di > dskip ? di : dskip;
        if (lo >= N) {
            // 没有约束：建 k 座再全产，最大化 (R-k)(f+k)
            ll R = finalT - t + 1;
            i128 k0 = ((i128)R - (i128)f) / 2;
            i128 best = 0;
            for (int d = -2; d <= 2; d++) {
                i128 k = k0 + d;
                if (k >= 0 && k <= (i128)R) {
                    i128 v = ((i128)R - k) * ((i128)f + k);
                    if (v > best) best = v;
                }
            }
            i128 v0 = (i128)R * f;
            if (v0 > best) best = v0;
            A += best;
            out = A;
            return true;
        }
        ll c = f + 1 - t;                       // 建厂段内恒量
        i128 farThr = 4 * A + (i128)c * c;
        // 近段/远段分界：u_j >= t + f + 1 为远段（此处 Mg(f+1,L) = floor((f+1+L)^2/4)）
        size_t hi = lower_bound(need.begin(), need.end(), make_pair(t + f + 1, (i128)0)) - need.begin();
        if (hi < lo) hi = lo;
        // 建厂此刻是否会顶不住：先查近段（下标更小，越界者必更早），再查远段
        size_t jstar = N;
        if (hi > lo) {
            i128 thrNear = A - (i128)(f + 1) * t;
            size_t jn = firstAbove(lo, hi, f + 1, thrNear, 1);
            if (jn < hi) jstar = jn;                  // 注意：firstAbove 未命中时返回右端
        }
        if (jstar == N && hi < N) {
            size_t jf = firstAbove(hi, N, c, farThr, 0);
            if (jf < N) jstar = jf;
        }
        if (jstar < N) {
            // 一路产到该进攻之后；途经的每个进攻时刻都要够
            ll tend = need[jstar].first + 1;
            size_t hit = lower_bound(need.begin(), need.end(), make_pair(tend, (i128)0)) - need.begin();
            if (hit > lo) {
                i128 thr = A - (i128)f * (t - 1);       // S_j - f*u_j <= A - f*(t-1)
                if (rangeMax(lo, hit, f, 1) > thr) return false;
            }
            A += (i128)(tend - t) * f;
            t = tend;
            continue;
        }
        // ---- 建厂段 ----
        i128 S0 = (i128)f + (i128)(finalT - t);
        i128 D = ((S0 + 1) * (S0 + 1)) / 4 - (S0 * S0) / 4;
        i128 Kub = D - (i128)f;                 // 收益判据给的上界
        i128 cap = (i128)need[dskip].first - t; // 建过该进攻就必死（A < S_j）
        if (cap < Kub) Kub = cap;
        if (Kub > (i128)(finalT - t + 1)) Kub = (i128)(finalT - t + 1);
        if (Kub <= 0) {
            // 建厂已不划算（此后单调不增）⇒ 剩下全程产坦克
            i128 thr = A - (i128)f * (t - 1);
            if (rangeMax(lo, N, f, 1) > thr) return false;
            A += (i128)(finalT - t + 1) * f;
            out = A;
            return true;
        }
        // far 段判据与 K 无关（c 在建厂段内恒量），整段只要 <= farThr 就永远安全
        bool farAllSafe = true;
        if (hi < N) {
            size_t fl0 = hi > lo ? hi : lo;
            farAllSafe = (fl0 >= N) || (rangeMax(fl0, N, c, 0) <= farThr);
        }
        // 谓词：连建 K 次仍满足全部进攻（关于 K 单调）
        // 先试上界（常常直接成立），再二分
        ll a = 1, b = (ll)Kub;                  // predicate(1) 恒真（上面已确认不卡）
        while (a < b) {
            ll mid = (a == b - 1) ? b : a + (b - a + 1) / 2;
            size_t hiw = lower_bound(need.begin(), need.end(),
                                     make_pair(t + f + 2 * mid - 1, (i128)0)) - need.begin();
            if (hiw < lo) hiw = lo;
            bool ok = true;
            if (hiw > lo) {
                // near: S_j - (f+mid)*u_j <= A - (f+mid)*(t+mid-1)
                i128 th = A - (i128)(f + mid) * (t + mid - 1);
                if (rangeMax(lo, hiw, f + mid, 1) > th) ok = false;
            }
            if (ok && !farAllSafe) {
                size_t fl = hiw > lo ? hiw : lo;
                if (fl < N && rangeMax(fl, N, c, 0) > farThr) ok = false;
            }
            if (ok) a = mid; else b = mid - 1;
        }
        f += (ll)a;
        t += (ll)a;
        while (di < N && need[di].first < t) {
            if (need[di].second > A) return false;
            di++;
        }
    }
    out = A;
    return true;
}

int main() {
    if (scanf("%d %lld", &n, &finalT) != 2) return 0;
    vector<pair<ll, i128> > raw;
    for (int i = 0; i < n; i++) {
        ll tm;
        long long x;
        if (scanf("%lld %lld", &tm, &x) != 2) break;
        i128 num = (i128)x;
        if (tm < 1 || tm > finalT) continue;
        if (num < 0) num = 0;
        raw.push_back(make_pair(tm, num));
    }
    sort(raw.begin(), raw.end());
    vector<pair<ll, i128> > cum;
    for (size_t i = 0; i < raw.size(); i++) {
        if (!cum.empty() && cum.back().first == raw[i].first) cum.back().second += raw[i].second;
        else cum.push_back(raw[i]);
    }
    i128 prefix = 0;
    for (size_t i = 0; i < cum.size(); i++) prefix += cum[i].second;
    i128 totalAttack = prefix;
    prefix = 0;
    for (size_t i = 0; i < cum.size(); i++) {
        prefix += cum[i].second;
        if (prefix <= 0) continue;
        if (!need.empty() && prefix <= need.back().second) continue;
        need.push_back(make_pair(cum[i].first, prefix));
    }
    if (finalT <= 0) { printf("0\n"); return 0; }
    if (finalT <= DP_LIMIT) { solveDp(totalAttack); return 0; }
    i128 ans = 0;
    if (!solveGreedy(ans)) { printf("twbzuobile\n"); return 0; }
    if (ans < totalAttack) { printf("twbzuobile\n"); return 0; }
    outNum(ans - totalAttack);
    return 0;
}
