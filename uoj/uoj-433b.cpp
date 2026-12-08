// UOJ #433 【集训队作业2018】串串  ——  version b (双路自适应 + series-link 等差段)
// 统计 s 的本质不同的“双回文子串”个数, 双回文 = a+b, a,b 均非空回文.
//
// 计数恒等式 (与 a 版相同, 已用 23,490 例穷举核过):
//   对每个起点 x:  S(x) = { L : ∃k, 1≤k<L, s[x..x+k) 回文 且 s[x+k..x+L) 回文 },
//                  T(x) = LCP(suffix x, 它在 SA 中的前一名)  (x 为 SA 首个后缀时 T=0).
//   答案 = Σ_x #{ L ∈ S(x) : L > T(x) }.
//   每个不同子串只在 SA 序里第一个后缀处被数一次; 全程精确比较, 无哈希.
//
// 本版相对 a 版只换 S(x) 的求值方式, 两路算的是同一个集合 (数学等价):
//   路 A (枚举): 逐 k ∈ A(x) 枚举 k + P(x+k) 全部元素, 排序去重.
//                代价 costA = Σ_{k∈A(x)} chainSize(x+k).
//   路 B (判定): 逐 L ∈ (T(x), m] 判定存在性, 用“回文后缀链”反查:
//                L ∈ S(x) ⟺ ∃ j ∈ 后缀链(x+L-1), 1 ≤ j ≤ L-1, 且 (L-j) ∈ A(x).
//                代价 costB = (m - T(x)) * #APs(A(x)).
//   每个 x 先估两路代价取小者. 退化串 a^n 走 B (每位置 O(log n)) ⇒ Θ(n log n);
//   随机串走 A (每位置 O(1) 元素) ⇒ Θ(n). 无按 n / 按字符表 / 按具体输入的分支特判.
//
// 等差段 (series link): diff[v]=len[v]-len[link[v]], slink[v]=链上第一个 diff 不同的祖先.
//   链上长度按 diff 段一次跳 ⇒ 段数 O(log n) (回文后缀链的标准性质).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 500000;
static const int ALPHA = 26;

// ---------------- 回文树 (含 diff / slink / 链长) ----------------
struct PalTree {
    int sz, last, cap;
    void freeNxt() { nxt.clear(); nxt.shrink_to_fit(); }   // 构造完成后释放转移表, 降 RSS
    vector<int> len, link, slink, diff, cnt, nxt;   // nxt 扁平 cap*ALPHA
    void init(int n_) {
        cap = n_ + 3;                               // eertree 节点数 ≤ n+2
        len.assign(cap, 0); link.assign(cap, 0); slink.assign(cap, 0);
        diff.assign(cap, 0); cnt.assign(cap, 0);
        nxt.assign((size_t)cap * ALPHA, 0);
        sz = 2; last = 1;
        len[0] = -1; len[1] = 0;                    // 0=奇根, 1=偶根
        link[0] = 0; link[1] = 0;
        diff[0] = diff[1] = 0; slink[0] = slink[1] = 0; cnt[0] = cnt[1] = 0;
    }
    inline int  get(int v, int c) const { return nxt[(size_t)v * ALPHA + c]; }
    inline void setn(int v, int c, int u) { nxt[(size_t)v * ALPHA + c] = u; }
    int add(int pos, const char* s) {
        int c = s[pos] - 'a';
        int cur = last;
        for (;;) {
            int l = len[cur];
            if (pos - 1 - l >= 0 && s[pos - 1 - l] == s[pos]) break;
            cur = link[cur];
        }
        int nx = get(cur, c);
        if (nx) { last = nx; return last; }
        int now = sz++;
        if (now >= cap) abort();                    // 越界保护 (断死而非静默)
        len[now] = len[cur] + 2;
        setn(cur, c, now);
        if (len[now] == 1) {
            link[now] = 1;
        } else {
            int v = link[cur];
            for (;;) {
                int l = len[v];
                if (pos - 1 - l >= 0 && s[pos - 1 - l] == s[pos]) break;
                v = link[v];
            }
            link[now] = get(v, c);
            if (link[now] == 0) abort();
        }
        diff[now]  = len[now] - len[link[now]];
        slink[now] = (diff[now] == diff[link[now]]) ? slink[link[now]] : link[now];
        cnt[now]   = cnt[link[now]] + 1;
        last = now;
        return last;
    }
};

// L 是否在 v 的回文后缀链上 (L ≥ 1). 按 diff 段跳 ⇒ O(#段)=O(log n)
static inline bool inChain(const PalTree& T, int v, int L) {
    if (L <= 0) return false;
    while (v > 1) {
        int lv = T.len[v];
        if (L > lv) return false;
        int d = T.diff[v];
        if (L >= T.len[T.slink[v]] + d && (lv - L) % d == 0) return true;
        v = T.slink[v];
    }
    return false;
}

// ---------------- 后缀数组 + LCP ----------------
struct SA {
    int n;
    vector<int> sa, rk, lcp;                        // lcp[i] = LCP(sa[i-1], sa[i])
    void build(const char* s, int n_) {
        n = n_;
        sa.resize(n); rk.resize(n); lcp.assign(n, 0);
        vector<int> tmp(n), cntv;
        int m = 256;
        cntv.assign(max(m, n) + 1, 0);
        for (int i = 0; i < n; i++) cntv[(unsigned char)s[i]]++;
        for (int i = 1; i < m; i++) cntv[i] += cntv[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cntv[(unsigned char)s[i]]] = i;
        rk[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            rk[sa[i]] = rk[sa[i - 1]] + (s[sa[i]] != s[sa[i - 1]]);
        for (int k = 1;; k <<= 1) {
            int classes = rk[sa[n - 1]] + 1;
            if (classes >= n) break;
            vector<int> s2(n);
            int p = 0;
            for (int i = n - k; i < n; i++) s2[p++] = i;
            for (int i = 0; i < n; i++) if (sa[i] >= k) s2[p++] = sa[i] - k;
            cntv.assign(classes + 1, 0);
            for (int i = 0; i < n; i++) cntv[rk[i]]++;
            for (int i = 1; i < classes; i++) cntv[i] += cntv[i - 1];
            for (int i = n - 1; i >= 0; i--) sa[--cntv[rk[s2[i]]]] = s2[i];
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++) {
                int a1 = sa[i - 1], a2 = sa[i];
                int b1 = a1 + k < n ? rk[a1 + k] : -1;
                int b2 = a2 + k < n ? rk[a2 + k] : -1;
                tmp[a2] = tmp[a1] + (rk[a1] != rk[a2] || b1 != b2);
            }
            rk.swap(tmp);
        }
        vector<int> pos(n);
        for (int i = 0; i < n; i++) pos[sa[i]] = i;
        int h = 0;
        for (int i = 0; i < n; i++) {
            int r = pos[i];
            if (r > 0) {
                int j = sa[r - 1];
                while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
                lcp[r] = h;
                if (h) h--;
            } else {
                lcp[r] = 0;
                h = 0;
            }
        }
    }
};

int main() {
    static char buf[MAXN + 8];
    // 只读 stdin, 一次读全; 不静默截断 (超长或非法字符 ⇒ abort)
    size_t got = fread(buf, 1, sizeof(buf) - 1, stdin);
    if (got + 1 >= sizeof(buf)) abort();
    buf[got] = 0;
    size_t n0 = 0;
    while (n0 < got && buf[n0] != '\n' && buf[n0] != '\r') n0++;
    int n = (int)n0;
    buf[n] = 0;
    if (n <= 0 || n > MAXN) abort();                // 约束: 1 ≤ |s| ≤ 5e5
    for (int i = 0; i < n; i++)
        if (buf[i] < 'a' || buf[i] > 'z') abort();
    if (n == 1) { fputs("0\n", stdout); return 0; }

    // T1: s 的回文树 —— 位置 e 的链 = 以 e 结尾的回文长度 (回文“后缀”)
    PalTree T1; T1.init(n);
    vector<int> nodeE(n);
    for (int i = 0; i < n; i++) nodeE[i] = T1.add(i, buf);
    T1.freeNxt();

    // T2: rev(s) 的回文树 —— rev 位置 p 的链 = s 起点 n-1-p 的回文“前缀”长度
    static char rev[MAXN + 8];
    for (int i = 0; i < n; i++) rev[i] = buf[n - 1 - i];
    rev[n] = 0;
    PalTree T2; T2.init(n);
    vector<int> nodeR(n);
    for (int i = 0; i < n; i++) nodeR[i] = T2.add(i, rev);
    T2.freeNxt();

    SA sa; sa.build(buf, n);

    long long ans = 0;
    vector<int> lens;
    for (int x = 0; x < n; x++) {
        int m = n - x;                              // 后缀长度
        int ax = nodeR[n - 1 - x];                  // A(x): 后缀 x 的回文前缀长度链
        int T = sa.lcp[sa.rk[x]];                   // 与 SA 前一名 LCP
        if (T >= m) continue;
        int need = m - T;                           // 路 B 待判定长度数

        // ---- 代价估计 ----
        long long costA = 0;
        int nAP = 0, v = ax;
        while (v > 1) {
            int d = T2.diff[v];
            int lo = T2.len[T2.slink[v]] + d;
            int cntAp = (T2.len[v] - lo) / d + 1;   // 段内 k 个数
            int kTop = T2.len[v];                   // 段内最大 k
            if (kTop > m - 1) kTop = m - 1;         // k 必须 < m (b 非空)
            nAP++;
            if (kTop >= 1) costA += (long long)cntAp * T2.cnt[nodeR[n - 1 - x - kTop]];
            v = T2.slink[v];
        }
        long long costB = (long long)need * (nAP + 1);

        if (costA <= costB) {
            // ---- 路 A: 枚举 k + P(x+k) ----
            lens.clear();
            v = ax;
            while (v > 1) {
                int d = T2.diff[v];
                int lo = T2.len[T2.slink[v]] + d;
                for (int k = T2.len[v]; k >= lo; k -= d) {
                    if (k >= m) continue;           // b 必须非空
                    int w = nodeR[n - 1 - x - k];   // P(x+k) 链 (rev 位置 n-1-x-k, 在 T2 里)
                    while (w > 1) {
                        int dw = T2.diff[w];
                        int lw = T2.len[T2.slink[w]] + dw;
                        int first = k + T2.len[w];
                        int last  = k + lw;
                        if (first > m) first = m;
                        if (last > m) last = m;
                        for (int L = first; L >= last; L -= dw) lens.push_back(L);
                        w = T2.slink[w];
                    }
                }
                v = T2.slink[v];
            }
            if (lens.empty()) continue;
            sort(lens.begin(), lens.end());
            lens.erase(unique(lens.begin(), lens.end()), lens.end());
            size_t lo2 = upper_bound(lens.begin(), lens.end(), T) - lens.begin();
            ans += (long long)(lens.size() - lo2);
        } else {
            // ---- 路 B: 逐 L 判定 (回文后缀链反查) ----
            int got = 0;
            for (int L = T + 1; L <= m; L++) {
                int w = nodeE[x + L - 1];
                int jmax = L - 1;                   // a 非空 ⇒ j ≤ L-1
                bool ok = false;
                while (w > 1 && !ok) {
                    int dw = T1.diff[w];
                    int lw = T1.len[T1.slink[w]] + dw;
                    int hw = T1.len[w];
                    int cur = hw;
                    if (cur > jmax) cur -= ((cur - jmax + dw - 1) / dw) * dw;
                    for (; cur >= lw && cur >= 1; cur -= dw)
                        if (inChain(T2, ax, L - cur)) { ok = true; break; }
                    w = T1.slink[w];
                }
                if (ok) got++;
            }
            ans += got;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
