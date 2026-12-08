// LibreOJ #6401  yww 与字符串
// ---------------------------------------------------------------------------
// 题意（题面落盘见 work/easy/loj6401_statement.md）
//   给定 S（小写字母，|S| = n）、位串 B（B[i]=='1' 表示 S[i] 是好的），以及 k。
//   区间 [l,r] 是"好的" <=> 其中坏的字母个数 <= k。
//   问有多少个不同的字符串 T，满足：T 在 S 中出现过，且存在 T 的一个出现位置
//   [l,r]，使 S[l..r] 是好的。（注意：T 只要"某一次"出现落在好区间即可，
//   见题面样例二对 "ab" 的解释 —— 不必每次出现都落在好区间。）
//
// ---------------------------------------------------------------------------
// 一、把"好区间"翻译成"每个右端点的最大合法长度"
//   令 bad[i] = [B[i] != '1']，P[0]=0, P[i+1]=P[i]+bad[i]（P 单调不减）。
//   区间 [l,r] 坏字母数 = P[r+1]-P[l] <= k  <=>  P[l] >= P[r+1]-k。
//
//   定义 g[i] = 以 i 结尾的、最长的好子串长度（0 表示以 i 结尾没有任何好子串）。
//   因为坏字母数关于区间长度单调不减，所以
//       "以 i 结尾、长度为 L 的子串是好的"  <=>  1 <= L <= g[i]。
//   于是 T 被计入  <=>  存在 T 的一个出现，其右端点 i 满足 |T| <= g[i]。
//
//   记 endpos(T) 为 T 在 S 中所有出现的右端点集合，则
//       T 被计入  <=>  |T| <= max_{i in endpos(T)} g[i]  =: G(T).
//   （max 与"存在"等价，这条是后面只存一个 max 的全部依据。）
//
//   求 g[i]：P[l] >= P[i+1]-k 的最小 l。P 单调 => l 随 i 单调不减 => 双指针 O(n)。
//   l 允许滑到 i+1（此时 g[i]=0，如 k=0 且 bad[i]=1），不是错误。
//
// 二、用后缀自动机把"不同子串"按 endpos 等价类分组
//   SAM 的每个状态 v（v != 根）代表这么一族子串：长度 L ∈ (len[link[v]], len[v]]，
//   且族内所有子串的 endpos 集合完全相同，都等于 endpos(v)。
//   因此对同一状态内所有长度，G(T) 的取值来源（那个 max）是同一个数：
//       M[v] := max_{i in endpos(v)} g[i]。
//   状态 v 内被计入的长度个数
//       = |{ L : len[link[v]] < L <= len[v],  L <= M[v] }|
//       = max(0, min(len[v], M[v]) - len[link[v]]).
//   答案 = 对所有非根状态求和。不同状态代表的子串集合互不相交且覆盖全部
//   不同子串（SAM 基本性质），故不重不漏。
//
//   M[v] 的求法：每个前缀 i 在 extend 后得到的状态 cur 满足 i ∈ endpos(cur)，
//   先置 M[cur] = max(M[cur], g[i])；再由 endpos(v) = ∪_{u: link[u]=v} endpos(u)
//   （后缀链接树的基本性质），按 len 从大到小把 M 沿 link 上推取 max 即可。
//   初值 0 合法：g[i] >= 0，且 M[v]=0 时上式贡献恰为 0（该状态没有合法出现）。
//
// 三、正确性自证（逐条，对应上面每一步）
//   (1) "L <= g[i]" 与 "[i-L+1, i] 好" 等价：
//       坏字母数是区间长度的单调不减函数；g[i] 是满足条件的最大长度，
//       故所有不超过它的长度都满足，超过它的都不满足。反之显然。
//   (2) "存在出现" 与 "|T| <= max g" 等价：有限集合上 max >= |T| <=> 存在元素 >= |T|。
//   (3) SAM 状态内长度连续区间 (len[link], len] 且 endpos 恒定，是 SAM 标准性质；
//       endpos(v) = ∪ endpos(子) 也是标准性质。故 M[v] 上推得到的是真正的 max。
//   (4) 计数式：区间 (a, b] 中 <= m 的整数个数 = max(0, min(b,m) - a)。代入
//       a = len[link[v]], b = len[v] 即得。max(0,·) 是区间为空的数学处理
//       （m <= len[link[v]] 时该状态没有一个长度可用），不是对数据的静默截断。
//   (5) 复杂度：SAM 线性；计数排序按 len 排 O(n+|Σ|)；总 O(n)，空间 O(n|Σ|)。
//
// 四、端点/退化核对（手算，均与程序一致）
//   k >= 坏字母总数：g[i] = i+1。对任意状态 v，endpos 中有 i 且 i+1 >= len[v]
//     （否则 v 不可能在 i 处结束），故 min(len[v],M[v]) = len[v]，
//     答案 = Σ(len[v]-len[link[v]]) = 不同子串总数 = n(n+1)/2 - Σlcp，符合子任务 4。
//   k = 0：只有全好区间；若某 i 处 bad[i]=1，双指针给出 l=i+1、g[i]=0，
//     该 endpos 位置不贡献，符合子任务 5。
//   n = 1：状态数 2；g[0] ∈ {0,1}，答案为 1（好）或 0（坏），下方对拍覆盖。
//   k 很大（1e5）时 P[i+1]-k 可能为负，双指针自然停在 l=0，无需特判。
//   本文件不用移位运算，"int >> b 且 b>=32 是 UB" 的坑不涉及；答案用 long long
//   （上界 n(n+1)/2 ≈ 5e9 超 int）。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100000 + 5;
static const int ALPHA = 26;

static char S[MAXN], B[MAXN];
static int pref[MAXN];   // pref[i] = S[0..i-1] 中坏字母数
static int gval[MAXN];   // gval[i] = 以 i 结尾的最长好子串长度

struct SuffixAutomaton {
    // 状态数上界 2n
    vector<array<int, ALPHA> > nxt;
    vector<int> link, len, best;
    int sz, last;

    void init(int n) {
        nxt.assign(2 * n + 5, array<int, ALPHA>());
        for (int i = 0; i < 2 * n + 5; ++i) nxt[i].fill(0);
        link.assign(2 * n + 5, -1);
        len.assign(2 * n + 5, 0);
        best.assign(2 * n + 5, 0);
        sz = 1;
        last = 0;
        link[0] = -1;
    }
    int newNode(int l) {
        int v = sz++;
        nxt[v].fill(0);
        link[v] = -1;
        len[v] = l;
        best[v] = 0;
        return v;
    }
    void extend(int c) {
        int cur = newNode(len[last] + 1);
        int p = last;
        while (p != -1 && nxt[p][c] == 0) {
            nxt[p][c] = cur;
            p = link[p];
        }
        if (p == -1) {
            link[cur] = 0;
        } else {
            int q = nxt[p][c];
            if (len[p] + 1 == len[q]) {
                link[cur] = q;
            } else {
                int clone = newNode(len[p] + 1);
                nxt[clone] = nxt[q];       // 拷贝转移
                link[clone] = link[q];
                best[clone] = 0;
                while (p != -1 && nxt[p][c] == q) {
                    nxt[p][c] = clone;
                    p = link[p];
                }
                link[q] = clone;
                link[cur] = clone;
            }
        }
        last = cur;
    }
};

// 核心求解：给定 S、B 与 k，返回答案。抽成函数便于本地穷举对拍（不影响提交）。
long long solve(const char *S, const char *B, int n, int k) {
    // 1) bad 前缀和（pref/gval 为文件级数组，每次调用整体重写，无残留）
    pref[0] = 0;
    for (int i = 0; i < n; ++i)
        pref[i + 1] = pref[i] + (B[i] == '1' ? 0 : 1);

    // 2) 双指针求 gval[i]：最小的 l 使 pref[l] >= pref[i+1]-k 且 l <= i+1
    {
        int l = 0;
        for (int i = 0; i < n; ++i) {
            int need = pref[i + 1] - k;   // 可能为负，pref[l] >= need 自动成立
            while (l <= i + 1 && pref[l] < need) ++l;
            gval[i] = (i + 1) - l;        // l 落在 [0, i+1]，长度 >= 0
        }
    }

    // 3) 建 SAM，同时把 gval[i] 挂到前缀 i 对应的状态上
    SuffixAutomaton sam;
    sam.init(n);
    for (int i = 0; i < n; ++i) {
        sam.extend(S[i] - 'a');
        int cur = sam.last;
        if (gval[i] > sam.best[cur]) sam.best[cur] = gval[i];
    }

    // 4) 按 len 计数排序，从长到短把 best 沿后缀链接上推取 max
    {
        int states = sam.sz;
        vector<int> cnt(n + 2, 0), order(states, 0);
        for (int v = 0; v < states; ++v) ++cnt[sam.len[v]];
        for (int i = 1; i <= n; ++i) cnt[i] += cnt[i - 1];
        for (int v = states - 1; v >= 0; --v) order[--cnt[sam.len[v]]] = v;  // 升序
        for (int i = states - 1; i >= 1; --i) {
            int v = order[i];
            int p = sam.link[v];
            if (p >= 0 && sam.best[v] > sam.best[p]) sam.best[p] = sam.best[v];
        }
    }

    // 5) 统计
    long long ans = 0;
    for (int v = 1; v < sam.sz; ++v) {
        int hi = sam.len[v];
        int cap = sam.best[v];            // M[v]
        int m = (cap < hi) ? cap : hi;    // min(len[v], M[v])
        int lo = sam.len[sam.link[v]];    // len[link[v]]
        if (m > lo) ans += (long long)(m - lo);
    }
    return ans;
}

int main() {
    if (scanf("%s", S) != 1) return 0;
    if (scanf("%s", B) != 1) return 0;
    int k;
    if (scanf("%d", &k) != 1) return 0;
    int n = (int)strlen(S);
    printf("%lld\n", solve(S, B, n, k));
    return 0;
}
