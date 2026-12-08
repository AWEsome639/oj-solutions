// LOJ #2246 「NOI2014」动物园
// 题面: https://loj.ac/p/2246   完整题面见 work/easy/loj2246_statement.md
//
// 题意（1-indexed）:
//   对每个前缀 S[1..i]，num[i] = 满足下面两条的「真 border」长度 k 的个数：
//     (a) S[1..k] == S[i-k+1..i]（既是前缀又是后缀，且 k < i）；
//     (b) 前后缀不重叠：2k <= i。
//   输出 prod_{i=1..L} (num[i]+1) mod 1e9+7。
//
// 算法推导（自己推的，证在下面）:
//   记 pi[i] = 前缀 i 的最长真 border 长度（KMP 的 next 数组），pi[1]=0。
//   记 bord[i] = 前缀 i 的「正 border 个数，含 i 自身」。
//     bord[0]=0, bord[i] = bord[pi[i]] + 1.
//     （border 链 i -> pi[i] -> pi[pi[i]] -> ... -> 0 上的每个正数恰好对应一个 border。）
//   对固定的 i，令 j = 前缀 i 的「长度不超过 i/2 的最长 border」（不存在则 j=0）。
//   断言: num[i] = bord[j].
//     证明: 先证「k 是 i 的 border 且 k<j」 <=> 「k 是前缀 j 的真 border」。
//        (=>) 因 j 是 i 的 border，有 S[1..j]=S[i-j+1..i]；在该等式内取长度 k 的后缀，
//             左边是 S[j-k+1..j]，右边是 S[i-k+1..i]；又 k 是 i 的 border 给出
//             S[1..k]=S[i-k+1..i]，故 S[1..k]=S[j-k+1..j]。
//        (<=) S[1..k]=S[j-k+1..j]=S[i-k+1..i]（第二个等号来自上面的 j 等式）。
//      于是「i 的、长度 <= j 的正 border」恰好是「j 的正 border 全体（含 j 自身）」，
//      个数为 bord[j]。又 j 已是 <= i/2 的最长 border，故它们正好是满足 (b) 的全部 k。
//   求 j 的 O(L) 做法（第二遍 KMP 式扫描）:
//      维护上一轮的 j（满足 2j <= i-1），先像 KMP 一样用 while 沿 pi 回退并尝试延长，
//      得到 i 的某个 border j'。因为所有满足 2k<=i 的 k 都有 k-1 <= j_{i-1}
//      （否则 k-1 是 i-1 的、长度超过 j_{i-1} 却仍 <= (i-1)/2 的 border，矛盾），
//      所以 j' 不小于任何合法 k；若 j' 越界（只可能在 i 为奇数时超出 1），
//      再沿 pi 回退到第一个满足 2j<=i 的 border，即所求。
//   答案 = prod (bord[j_i] + 1)（j_i 为 0 时 bord[0]+1 = 1，即 num=0）。
//
// 复杂度: 每组 O(L) 时间、O(L) 内存；总计 O(sum L) <= 5e6。
//   两个 while 的摊还: 第一遍是标准 KMP；第二遍 j 每轮最多 +1，回退总次数 <= 增加总次数。
//
// 子任务覆盖表（题面测试点 1..10，见 statement 末尾）:
//   L <= 50        : 测试点 1        -> O(L) 覆盖
//   L <= 200       : 测试点 2,3      -> O(L) 覆盖
//   L <= 10000     : 测试点 4,5      -> O(L) 覆盖
//   L <= 100000    : 测试点 6        -> O(L) 覆盖
//   L <= 200000    : 测试点 7        -> O(L) 覆盖
//   L <= 500000    : 测试点 8        -> O(L) 覆盖
//   L <= 1000000   : 测试点 9,10     -> O(L) 覆盖
//   所有测试点 n<=5、内存 512 MiB；本程序静态数组约 9 MiB，安全。
//
// 易错点（自造反例见 stress 报告）:
//   * 不能用「i 的全部 border 数」代替 num[i]：S="aaaaaa" 时 i=6 的全部真 border 是
//     a,aa,aaa,aaaa,aaaaa 共 5 个，而 num[6]=3（a,aa,aaa）。正确输出 144；
//     若写成 bord[pi[i]] 会得 720。
//   * 恰好 2k==i 是合法的（"aa" 的 num 为 1），cap 必须用 2*j > i 而非 >=。
//   * 求 j 时必须先延长再回退；顺序反过来会漏掉 i 的合法 border。
//
// 本文件不含 int 移位；2*j <= 2e6 在 int 内；乘法用 long long（< 1e15）。
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static const int MAXL = 1000000 + 5;

static char s[MAXL];   // 1-indexed
static int pi_[MAXL];  // 最长真 border
static int bord[MAXL]; // 正 border 个数（含自身）

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%s", s + 1) != 1) return 0;
        int L = (int)strlen(s + 1);

        // 第一遍: KMP 前缀函数 + border 链长度。
        pi_[1] = 0;
        bord[0] = 0;
        bord[1] = bord[pi_[1]] + 1; // = 1
        for (int i = 2; i <= L; ++i) {
            int k = pi_[i - 1];
            while (k > 0 && s[k + 1] != s[i]) k = pi_[k];
            if (s[k + 1] == s[i]) ++k;
            pi_[i] = k;
            bord[i] = bord[k] + 1;
        }

        // 第二遍: 维护 j = 最长的不重叠 border 长度，累乘 num[i]+1。
        long long ans = 1;
        int j = 0;
        for (int i = 2; i <= L; ++i) {
            while (j > 0 && s[j + 1] != s[i]) j = pi_[j];
            if (s[j + 1] == s[i]) ++j;
            while (j > 0 && 2 * j > i) j = pi_[j];
            ans = ans * (bord[j] + 1) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
