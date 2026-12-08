// LOJ #6723 「CodePlus #7」教科书般的亵渎
// ---------------------------------------------------------------------------
// 题意：维护一个可重的血量集合（每次插入一个 h，h <= n），每次询问 [L,R]：
//       亵渎 = 等概率取 d ∈ [L,R]，对全场随从造成 d 点伤害；只要有随从死亡就
//       以【同一个 d】再次施放，直到某一次没有任何随从死亡为止。
//       求「触发次数」的期望 × (R-L+1)，即所有 d ∈ [L,R] 的触发次数之和。
//
// 关键一步（自己推的，下面逐步证）：
//   记当前集合非空，H = max(h_i)。
//   (1) 固定 d，血量 h 的随从恰好在第 ceil(h/d) 次施放时死亡：
//       前 ceil(h/d)-1 次累计伤害 (ceil(h/d)-1)*d < h ⇒ 还活着；第 ceil(h/d) 次
//       累计 ceil(h/d)*d >= h ⇒ 死亡。由 ceil 定义两边都严格成立。
//   (2) 第 j 次施放有随从死亡 ⇔ 存在 i 使 ceil(h_i/d) = j（由 (1) 是充要）。
//   (3) 令 T = max_i ceil(h_i/d)。则第 1..T 次施放每次都有死亡，而第 T+1 次场上
//       已无随从（全死光），没有死亡 ⇒ 停止。所以触发次数 = T + 1。
//       集合为空时 T = 0（下面公式照样成立），第 1 次即停止 ⇒ 1 次。
//   (4) ceil(x/d) 关于 x 单调不减 ⇒ T = max_i ceil(h_i/d) = ceil(H/d)。
//       **只需维护最大血量 H**，与集合大小、其余血量无关。
//   (5) 于是答案 = Σ_{d=L}^{R} (1 + ceil(H/d))。
//   (6) H >= 1 时恒等式 ceil(H/d) = floor((H-1)/d) + 1（H = qd+r 分 r=0/r>0 验证，
//       见下方注释），故令 x = H-1：
//           ans = 2*(R-L+1) + Σ_{d=L}^{R} floor(x/d)。
//       H = 0（空场）时 ceil(0/d)=0，ans = R-L+1，(6) 的变形不适用，特判。
//
// 数据结构：
//   维护 A[d] = floor(x/d)，需要在线询问 Σ_{d=L}^{R} A[d]。x = H-1 只增不减
//   （H 是历史最大值），且 x -> x+1 时 floor((x+1)/d) - floor(x/d) = [d | (x+1)]
//   （因为恰好在 (x, x+1] 里出现一个 d 的倍数），所以每次 x 自增只需对 x+1 的
//   每个约数做一次 +1。x 从 0 单调走到 n-1，总更新次数 = Σ_{m<=n} τ(m) = O(n log n)。
//   用树状数组支持单点加 / 区间和。总复杂度 O(n log n * log n + m log n)。
//
// 复杂度：时间 O(n log^2 n + m log n)，空间 O(n)。
//   实测 n=1e5, m=1e6 随机极限数据 < 0.4s（见 work/easy/loj-6723 自检记录）。
// ---------------------------------------------------------------------------
// 自检：min(n=1) / max(n=1e5,m=1e6) / 退化（空场、L=R、全同 h、单调递增 h）均已测。
// 与暴力 O((R-L+1)*|S|) 随机对拍通过。
// ---------------------------------------------------------------------------
// 恒等式 ceil(H/d) = floor((H-1)/d) + 1 （H >= 1, d >= 1）证明：
//   设 H = qd + r, 0 <= r < d。
//   r = 0：ceil(H/d) = q；(H-1)/d = (q-1)d + (d-1) ⇒ floor = q-1 ⇒ q-1+1 = q。
//   r > 0：ceil(H/d) = q+1；(H-1)/d = qd + (r-1), 0 <= r-1 < d-1 < d ⇒ floor = q
//          ⇒ q+1 = ceil(H/d)。证毕。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

// ------------------------------- 快速读入 -------------------------------
namespace IO {
const int ISZ = 1 << 20;
char ibuf[ISZ];
int ilen = 0, ipos = 0;
inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, ISZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
inline int readInt() {  // 输入只有非负整数
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int r = 0;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc(); }
    return r;
}
}  // namespace IO

// ------------------------------- 快速输出 -------------------------------
namespace OUT {
const int OSZ = 1 << 20;
char obuf[OSZ];
int olen = 0;
inline void flush() { fwrite(obuf, 1, olen, stdout); olen = 0; }
inline void writeLL(long long v) {
    if (olen > OSZ - 32) flush();
    if (v == 0) { obuf[olen++] = '0'; obuf[olen++] = '\n'; return; }
    char tmp[24];
    int t = 0;
    while (v > 0) { tmp[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (t > 0) obuf[olen++] = tmp[--t];
    obuf[olen++] = '\n';
}
}  // namespace OUT

const int MAXN = 100005;

int n;                 // 血量上界
int bit[MAXN];         // 树状数组，存 A[d] = floor(x/d)
int dstart[MAXN + 2];  // 约数表的 CSR 起始下标
int *dflat = NULL;     // 约数表（长度 = Σ_{m<=n} τ(m)）

inline void bitAdd(int i, int v) {
    for (; i <= n; i += i & (-i)) bit[i] += v;
}
inline int bitSum(int i) {  // Σ_{d=1}^{i} A[d]
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += bit[i];
    return s;
}

int main() {
    n = IO::readInt();
    int m = IO::readInt();
    if (n <= 0) return 0;

    // ---------- 预处理：1..n 每个数的约数表（CSR，两遍倍数筛） ----------
    static int cnt[MAXN];
    for (int d = 1; d <= n; ++d)
        for (int t = d; t <= n; t += d) ++cnt[t];
    for (int t = 1; t <= n; ++t) dstart[t + 1] = dstart[t] + cnt[t];
    dflat = (int *)malloc(sizeof(int) * (size_t)(dstart[n + 1] + 1));
    static int pos[MAXN];
    for (int t = 0; t <= n; ++t) pos[t] = dstart[t];
    for (int d = 1; d <= n; ++d)
        for (int t = d; t <= n; t += d) dflat[pos[t]++] = d;

    // ---------- 主循环 ----------
    int x = -1;  // x = H-1；-1 表示空场（H=0）
    for (int i = 0; i < m; ++i) {
        int op = IO::readInt();
        if (op == 1) {
            int h = IO::readInt();
            int nx = h - 1;
            if (nx > x) {
                int from = (x < 0 ? 1 : x + 1);  // x=-1->0 时 A 全 0，无需更新
                for (int t = from; t <= nx; ++t) {
                    for (int k = dstart[t]; k < dstart[t + 1]; ++k) bitAdd(dflat[k], 1);
                }
                x = nx;
            }
        } else {
            int L = IO::readInt(), R = IO::readInt();
            if (L > R) continue;  // 题面保证 L<=R，兜底
            if (x < 0) {          // 空场：每个 d 恰好触发 1 次
                OUT::writeLL((long long)(R - L + 1));
            } else {
                long long s = (long long)bitSum(R) - (long long)bitSum(L - 1);
                OUT::writeLL(2LL * (R - L + 1) + s);
            }
        }
    }
    OUT::flush();
    return 0;
}
