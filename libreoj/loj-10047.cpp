// LOJ #10047 「一本通 2.2 练习 3」似乎在梦中见过的样子
// 原题：2014 年湖北省队互测 Week2（BZOJ 3620）
//
// 题意：给长度 n 的小写串 S 和整数 k，数有多少个「位置」上的子串形如 A+B+A，
//       要求 |A| >= k、|B| >= 1。位置不同算不同子串；同一位置、不同拆分算同一个。
//       => 答案 = 满足条件的 (左端点 l, 长度 L) 对数，每个 (l, L) 至多计一次。
//
// 关键转化：子串 T = S[l..l+L-1] 能拆成 A+B+A（|A|=a, |B|>=1）
//           <=> T 有长度为 a 的 border（前缀 a 个字符 == 后缀 a 个字符），
//               且 2a < L（等价于 |B| = L-2a >= 1）。
//           所以对固定 l，只需知道每个前缀长度 L 的「最短的、长度 >= k 的 border」s：
//           存在合法拆分 <=> s 存在且 2s < L（s 是 >=k 的 border 中最小的，它若都不满足
//           2a < L，更大的 border 更不可能满足；它满足则取 a=s 即可）。
//
// 求 s：记 fail[L-1] = 前缀 T[0..L-1] 的最长真 border 长度 p。
//       - p < k：T 的所有 border 都 < k，s(L) = 0；
//       - 否则 T 的 border 集合 = {p} ∪ (前缀 p 的 border 集合)，
//         故 s(L) = s(p) 若 s(p) != 0，否则 = p（此时前缀 p 没有 >=k 的真 border，p 最小）。
//       由于 p < L，s(p) 在算 L 之前已经算好，一次 KMP 扫描即可 O(1) 递推。
//
// 复杂度：每个左端点跑一次 KMP，单次 O(n)，总时间 O(n^2)（n<=1.5e4，约 1.1e8 次内层迭代），
//         空间 O(n)（fail 数组 + s 数组 + 串本身，约 200 KB 静态数组）。
#include <cstdio>
#include <cstring>

static const int MAXN = 20005;  // n <= 15000

static char str[MAXN];       // 输入串 S
static int failArr[MAXN];    // 当前后缀 T 的 KMP 前缀函数：failArr[i] = pi(T[0..i])
static int minBorder[MAXN];  // minBorder[L] = 前缀 T[0..L-1] 的最短 border 长度（要求 >= k）

int main() {
    if (std::scanf("%s", str) != 1) return 0;  // 第一行：串 S（小写字母，无空白）
    int k = 0;
    if (std::scanf("%d", &k) != 1) return 0;   // 第二行：k

    const int n = (int)std::strlen(str);
    long long ans = 0;

    // 最短的合法子串长度为 2k+1；左端点更靠后不可能产生贡献，直接截断枚举范围
    for (int l = 0; l + 2 * k + 1 <= n; ++l) {
        const int len = n - l;   // 后缀 T = S[l..n-1] 的长度
        const char *t = str + l; // T 的起始地址

        failArr[0] = 0;
        minBorder[0] = 0;
        minBorder[1] = 0;        // 长度 1 的前缀没有真 border

        int p = 0;               // KMP 前缀函数指针：当前处理到 T[i] 时 p = failArr[i-1]
        for (int i = 1; i < len; ++i) {
            const char c = t[i];

            // ---- 标准 KMP 前缀函数，对后缀 T 自身求 ----
            while (p > 0 && c != t[p]) p = failArr[p - 1];
            if (c == t[p]) ++p;
            failArr[i] = p;

            // ---- 递推 minBorder[L]（L = i+1，即前缀 T[0..i]）----
            const int L = i + 1;
            int s = 0;
            if (p >= k) s = minBorder[p] ? minBorder[p] : p;
            minBorder[L] = s;

            // 该前缀可拆成 A+B+A（取 |A|=s），B 非空由 2s < L 保证
            if (s != 0 && 2 * s < L) ++ans;
        }
    }

    std::printf("%lld\n", ans);
    return 0;
}
