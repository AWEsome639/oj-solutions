// LibreOJ #10051 「一本通 2.3 例 3」Nikitosh 和异或
// 原题：CODECHEF September Challenge 2015 REBXOR
// 做法：前缀异或 + 两棵「增量二进制 Trie」（正向求 pre[]，反向求 suf[]）
//       答案 = max_{1<=s<N} ( pre[s] + suf[s+1] )
// 复杂度：O(N * 30) 时间，O(N * 30) 空间（30 = 值域位数，A_i<=1e9<2^30）
//
// ───────────────────────── 推导（全部自证，不引用结论）─────────────────────────
// 【0】记号
//   前缀异或 P[0]=0，P[i]=A[1]^A[2]^…^A[i]。
//   则子段异或 xor(l,r) = A[l]^…^A[r] = P[r]^P[l-1]（异或的自逆性：同值两次抵消）。
//   pre[i] = 只用一个非空子段、且完全落在 [1..i] 内时能取到的最大异或值。
//   suf[i] = 只用一个非空子段、且完全落在 [i..N] 内时能取到的最大异或值。
//   由于所有异或值非负，pre/suf 均 >= 0，下面的 0 哨兵是 max 的单位元。
//
// 【1】核心定理：两个不相交子段的最优解 = 某个拆分点的「前缀 max + 后缀 max」
//   命题：ans = max_{1<=s<=N-1} ( pre[s] + suf[s+1] )。
//   证明（两个方向都证，缺一不可）：
//   (a) 右式每一项都不超过 ans：
//       对任意 s，存在子段 [l1,r1]⊆[1..s] 达到 pre[s]，存在 [l2,r2]⊆[s+1..N]
//       达到 suf[s+1]。于是 r1<=s<s+1<=l2，即 r1<l2，且 l1<=r1、l2<=r2，
//       这四元组满足题面全部约束，其和恰为 pre[s]+suf[s+1] <= ans。
//   (b) ans 不超过右式：
//       任取一组可行 (l1,r1,l2,r2)，取拆分点 s=r1。因 r1<l2<=N，有 1<=s<=N-1，
//       且 l2>=r1+1=s+1。由 pre/suf 的定义（它们取的是「该区间内所有子段」的最大）：
//         xor(l1,r1) <= pre[r1] = pre[s]，
//         xor(l2,r2) <= suf[s+1]（因 [l2,r2]⊆[s+1..N]），
//       两式相加：该可行解的值 <= pre[s]+suf[s+1] <= 右式。
//       对最优解也成立，故 ans <= 右式。
//   (a)(b) 合起来即得等号。
//   注意这里「两段之间的空隙」不是漏洞：拆分点直接取 s=r1，后缀从 r1+1 起算，
//   空隙里的元素既不进 pre 也不进 suf，照样合法；而不取 s=r1 的拆分只会更松。
//
// 【2】pre[] 的增量计算
//   令 E[i] = max_{0<=j<i} ( P[j] ^ P[i] )，即「以 i 结尾的子段」的最大异或。
//   断言 pre[i] = max(pre[i-1], E[i])。
//   证明：pre[i] 考虑的是全体 0<=j<k<=i。按 k 分类：k<=i-1 的全体恰好是 pre[i-1]
//   的定义域；k=i 的全体恰好是 E[i] 的定义域。两类取 max 即得，且两类都非空
//   （i>=1 时 j=0,k=1 已在 k<=i 里；i=1 时只有 k=1 一类，pre[0] 用 0 哨兵不影响）。
//   所以只需在扫到 i 时能回答「已插入的 P[0..i-1] 中，与 P[i] 异或最大的那个」。
//   做法：把 P[0..i-1] 依次插入二进制 Trie，查询 P[i] 即 E[i]；查询完再把 P[i] 插入，
//   供 i+1 使用。循环前先插入 P[0]。这样第 i 步 Trie 内的集合恰为 {P[0..i-1]}。
//   —— 这就是「可持久化 Trie」在本问题里的退化形态：每次只查「全部历史版本之并」，
//   而历史版本是单调增长的，故只需维护最新的那一版，不必真的持久化。
//   附注（对拍时发现的等价事实，已用变异测试验证）：最终答案其实不依赖 pre 的「继承」。
//   把左段钉死在拆分点（只用 E[s]）答案也不变：最优解取 s=r1 时，E[r1] 已覆盖 [l1,r1]、
//   suf[r1+1] 已覆盖 [l2,r2]；而任意 s 的 E[s]+suf[s+1] 本身又是可行解。
//   这里保留 pre 的继承，只为与 pre 的字面定义一致、与 suf 对称，不影响正确性。
//
// 【3】Trie 查询「与 v 异或最大的已插入值」的正确性（贪心引理）
//   从最高位 b=29 往低位走，每步尽量走与 v 的当前位相反的孩子（异或该位得 1）。
//   命题：如此得到的值就是最大异或。
//   证明：设两条候选路径在第 b 位第一次分叉，一条得 bit=1、一条得 bit=0。
//   两者高位完全相同，而 2^b > 2^b-1 = sum_{t=0}^{b-1} 2^t，
//   故无论低位怎么填，第 b 位为 1 的那条都严格更大。因此「该位能取 1 就必须取 1」；
//   反之若相反孩子不存在，所有候选该位都只能是同一个值，取唯一存在的分支不损失任何东西。
//   对位数做归纳：每一步都在「已确定高位的候选集」里做不劣的选择，最终即全局最优。
//   路径必然走得通：每个插入值的 30 位都被完整建链，故每层至少有一个孩子。
//
// 【4】suf[] 的对称计算（下标是最容易错的地方，逐个核对）
//   从 i=N 递减到 1。第 i 步开始前要求 Trie 内恰为 {P[i..N]}：
//   · 初始插入 P[N]，满足 i=N 时的要求；
//   · 第 i 步查询 P[i-1]：候选是 P[k] (k>=i)，得 P[i-1]^P[k] = xor(i,k)，
//     且 i-1<k 必成立 ⇒ 全是合法子段，其最大值即「以 i 开头的子段」的最大异或 B[i]；
//   · suf[i] = max(suf[i+1], B[i])（按开头分类，同【2】的道理）；
//   · 再把 P[i-1] 插入，使第 i-1 步的集合变成 {P[i-1..N]}。
//   循环结束于 i=1，此后不再使用，无副作用。
//   suf[N+1] 只作 0 哨兵（真实 suf 值都 >=0，max 不被它影响），且最终答案只用到 suf[2..N]。
//
// 【5】边界、值域与坑
//   · N=2：唯一可行拆分 s=1，pre[1]=A[1]，suf[2]=A[2]，输出 A[1]+A[2]，正确。
//   · 全 0：任意子段异或为 0，答案 0；pre/suf 全 0，累加 0。
//   · 值域 0..1e9 < 2^30 ⇒ 只需 bit 29..0，共 30 层；单个异或 <= 2^30-1，
//     两项之和 <= 2^31-2，用 long long 累加（不依赖 int 边界的运气）。
//   · 移位纪律：本文件所有移位位数 b<=29<32，且写成 1u<<b、用 unsigned 右移，
//     绝无 int>>b (b>=32) 的未定义行为；也没有任何 clamp 兜底。
//   · 内存上界：每插入一个数最多新建 30 个结点，(N+1)*30+1 个结点；结点 u 的两个孩子
//     交错存在 ch[2u]、ch[2u+1]（同一 cache line，查询少一次跨数组访存），
//     共 2*(N+1)*30 个 int ≈ 91.6 MiB（N=4e5），在常见 256MB 限制内。
//     第二趟复用同一块内存：重置根与计数器，且「新分配结点」时把孩子清零，
//     不会读到上一趟的残值（这是复用数组唯一需要的额外动作）。
//   · 两趟各有一处「最后一次插入」是多余的（之后没有查询），直接省掉，不影响结果。
//   · n=1 不在数据范围（2<=N）；若真读到 n=1，答案循环为空、输出 0，不会越界崩溃。
//
// 【6】自检口径
//   官方样例、n=2、全 0、值域上界、最大 n 均单独跑过；
//   随机对拍用 O(n^2) 枚举全部子段求 pre/suf 的独立暴力作 oracle（并先用 O(n^4)
//   直接枚举两个子段的更慢 oracle 校验过该 oracle 本身），变异分组统计、负对照 0。

#include <bits/stdc++.h>
using namespace std;

namespace io {
const int SZ = 1 << 20;
char buf[SZ];
int len = 0, pos = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, SZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}
inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = gc();
    }
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    if (neg) x = -x;
    return true;
}
}  // namespace io

int main() {
    int n;
    if (!io::readInt(n)) return 0;

    vector<int> px(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int v;
        io::readInt(v);
        px[i] = px[i - 1] ^ v;
    }

    const int BITS = 30;                     // A_i <= 1e9 < 2^30，最高有效位是 29
    const int MAXNODE = (n + 1) * BITS + 2;  // 每插入一个数最多新建 BITS 个结点
    unique_ptr<int[]> chbuf(new int[2 * (size_t)MAXNODE]);
    int *const ch = chbuf.get();  // 结点 u 的孩子：ch[2u]（bit=0）、ch[2u+1]（bit=1）
    ch[0] = 0;
    ch[1] = 0;  // 0 号结点是根，孩子为 0 表示「不存在」
    int cnt = 0;

    auto insert = [&](int v) {
        int u = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (int)((unsigned)v >> b) & 1;
            int &slot = ch[2 * u + bit];
            if (slot == 0) {
                int nn = ++cnt;
                ch[2 * nn] = 0;
                ch[2 * nn + 1] = 0;
                slot = nn;
            }
            u = slot;
        }
    };
    auto query = [&](int v) {
        int u = 0, res = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (int)((unsigned)v >> b) & 1;
            int opp = ch[2 * u + (bit ^ 1)];
            if (opp != 0) {  // 能异或出 1 就一定要
                res |= (int)(1u << b);
                u = opp;
            } else {  // 否则只能走同侧（该孩子必然存在）
                u = ch[2 * u + bit];
            }
        }
        return res;
    };

    vector<int> pre(n + 2, 0), suf(n + 3, 0);

    // 正向：pre[i] = max( pre[i-1], max_{j<i} P[j]^P[i] )
    insert(px[0]);
    int best = 0;
    for (int i = 1; i <= n; ++i) {
        int cur = query(px[i]);
        if (cur > best) best = cur;
        pre[i] = best;
        if (i < n) insert(px[i]);  // i=n 时插入后无查询，省掉
    }

    // 反向：suf[i] = max( suf[i+1], max_{k>=i} P[i-1]^P[k] )
    ch[0] = 0;
    ch[1] = 0;
    cnt = 0;
    insert(px[n]);
    best = 0;
    for (int i = n; i >= 1; --i) {
        int cur = query(px[i - 1]);
        if (cur > best) best = cur;
        suf[i] = best;
        if (i > 1) insert(px[i - 1]);  // i=1 时插入后无查询，省掉
    }

    long long ans = 0;
    for (int s = 1; s <= n - 1; ++s) {
        long long cand = (long long)pre[s] + (long long)suf[s + 1];
        if (cand > ans) ans = cand;
    }
    printf("%lld\n", ans);
    return 0;
}
