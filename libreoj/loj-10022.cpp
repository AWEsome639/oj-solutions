// LibreOJ #10022 「一本通 1.3 练习 1」埃及分数
// 来源: BIO 1997 Round 1 Question 3
//
// 题意: 把 a/b 写成若干互不相同的单位分数 1/x 之和。
// 比较规则(题面):
//   1) 项数越少越好;
//   2) 项数相同时 "最小的分数越大越好" —— 即最大分母越小越好;
//      若有多个并列最优解, 任一均可 (题面明确 "可能有多个最优解", checker 为 spj)。
// 题面保证最优解的最小分数 >= 1e-7, 因此最优解的所有分母 <= 1e7。
//
// 做法: 项数 d = 1,2,3,... 迭代加深。每一层用精确整数分数(__int128)做 DFS,
//       分母严格递增; 剪枝:
//   (1) 剩余 k 项每项 >= 1/bound (bound = 当前允许的最大分母)
//       => rem/den >= k/bound, 否则无解;
//   (2) 剩余 k 项的分母都 > prevX, 故每项 < 1/(prevX+1)
//       => rem/den < k/(prevX+1), 否则无解;
//   (3) 下一个分母 xi 是剩余各项里最小的, 故和 <= k/xi
//       => xi <= k*den/rem;
//   (4) 分支定界: 一旦找到一组解, 用它的最大分母收紧 bound,
//       之后只找最大分母更小的解 —— 从而得到「最大分母最小」的最优解。
// 全程整数运算, 不使用 double。
#include <cstdio>
#include <vector>

typedef __int128 i128;

namespace {

const long long kMaxDen = 10000000LL;  // 1e7, 题面保证上界

std::vector<long long> g_path;         // 当前搜索路径(分母递增)
std::vector<long long> g_ans;          // 已找到的最优解
long long g_bestMax;                   // 已找到的最优解的最大分母(解必须严格小于它)

i128 gcd128(i128 a, i128 b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        i128 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

// 剩余分数 rem/den, 还能放 left 项, 且所有分母必须 > prevX、< g_bestMax
void dfs(i128 rem, i128 den, int left, long long prevX) {
    const long long bound = g_bestMax - 1;  // 允许的最大分母(含), 恒 <= kMaxDen
    // (1) 每项 >= 1/bound
    if (rem * (i128)bound < (i128)left * den) return;
    // (2) 每项 < 1/(prevX+1)
    if (rem * ((i128)prevX + 1) > (i128)left * den) return;

    if (left == 1) {
        if (den % rem != 0) return;          // 必须恰好是单位分数
        const i128 x = den / rem;
        if (x <= (i128)prevX) return;
        if (x > (i128)bound) return;
        g_bestMax = (long long)x;            // 收紧界, 只会更好
        g_ans = g_path;
        g_ans.push_back((long long)x);
        return;
    }

    // 至少还剩两项(或 left==2 时的第二项), 故必须有 1/xi < rem/den, 即 xi > den/rem
    i128 lo = den / rem + 1;
    if (lo <= (i128)prevX) lo = (i128)prevX + 1;
    i128 hi = ((i128)left * den) / rem;      // (3)
    if (hi > (i128)bound) hi = (i128)bound;

    if (left == 2) {
        // 1/x + 1/y = rem/den, prevX < x < y <= bound
        // 精确上下界(比 (1)(2) 更紧, 只在数值不大时做, 防止乘积溢出):
        //   最大可能和 = 1/(prevX+1) + 1/(prevX+2)
        //   最小可能和 = 1/bound + 1/(bound-1)
        if (rem < (i128)1000000000000000LL && den < (i128)1000000000000000LL) {
            if (rem * ((i128)prevX + 1) * ((i128)prevX + 2) >
                ((i128)2 * prevX + 3) * den) return;
            if (rem * (i128)bound * ((i128)bound - 1) <
                ((i128)2 * bound - 1) * den) return;
        }
        // y = den*x/(rem*x-den)。由 y <= bound 解出 x >= bound*den/(bound*rem-den);
        // 由 y > x 解出 x < 2*den/rem。两头一夹, 扫描区间比 ceil(den/rem)..2*den/rem 更窄。
        const i128 t = (i128)bound * rem - den;
        if (t > 0) {
            const i128 lo2 = ((i128)bound * den + t - 1) / t;
            if (lo < lo2) lo = lo2;
        }
        const i128 hi2 = (2 * den - 1) / rem;
        if (hi > hi2) hi = hi2;
        if (lo > hi) return;
        const unsigned long long ullMax = ~0ULL;
        const i128 needP = den * (hi + 1);
        const i128 needN = rem * (hi + 1);
        if (needP <= (i128)ullMax && needN <= (i128)ullMax) {
            // 64 位快路: num/prod 只做加法递推, 避免 __int128 乘除法
            unsigned long long num = (unsigned long long)(rem * lo - den);  // > 0
            unsigned long long prod = (unsigned long long)(den * lo);
            const unsigned long long stepN = (unsigned long long)rem;
            const unsigned long long stepP = (unsigned long long)den;
            for (i128 xi = lo; xi <= hi; ++xi, num += stepN, prod += stepP) {
                if (prod % num != 0) continue;
                const unsigned long long y = prod / num;
                if (y <= (unsigned long long)xi) continue;
                if (y >= (unsigned long long)g_bestMax) continue;
                g_bestMax = (long long)y;
                g_ans = g_path;
                g_ans.push_back((long long)xi);
                g_ans.push_back((long long)y);
            }
        } else {
            i128 num = rem * lo - den;
            i128 prod = den * lo;
            for (i128 xi = lo; xi <= hi; ++xi, num += rem, prod += den) {
                if (prod % num != 0) continue;
                const i128 y = prod / num;
                if (y <= xi) continue;
                if (y >= (i128)g_bestMax) continue;
                g_bestMax = (long long)y;
                g_ans = g_path;
                g_ans.push_back((long long)xi);
                g_ans.push_back((long long)y);
            }
        }
        return;
    }

    for (i128 xi = lo; xi <= hi; ++xi) {
        if (xi >= (i128)g_bestMax) break;             // 不可能再变好
        const i128 num = rem * xi - den;              // > 0
        i128 dnm = den * xi;
        const i128 g = gcd128(num, dnm);
        const i128 r2 = num / g;
        const i128 d2 = dnm / g;
        g_path.push_back((long long)xi);
        dfs(r2, d2, left - 1, (long long)xi);
        g_path.pop_back();
    }
}

// 在分母上限 B 下完整搜一遍: 找到的最大分母一定 <= B, 而 dfs 内部会把界逐步收到最小,
// 因此一旦有解, g_ans 就是「该项数下最大分母最小」的那组解。
bool searchWithBound(i128 rem, i128 den, int d, long long B) {
    g_path.clear();
    g_ans.clear();
    g_bestMax = B + 1;
    dfs(rem, den, d, 0);
    return !g_ans.empty();
}

bool solve(long long a, long long b, std::vector<long long> &out) {
    const i128 g = gcd128(a, b);
    const i128 rem = (i128)a / g;
    const i128 den = (i128)b / g;
    for (int d = 1; d <= 24; ++d) {
        // 分母上限的必要下界: 每项 >= 1/B => rem/den >= d/B; 另需 B >= d (d 个互异正整数)
        i128 lb = ((i128)d * den + rem - 1) / rem;
        if (lb < (i128)d) lb = (i128)d;
        if (lb > (i128)kMaxDen) continue;  // 该深度不可能有解
        // 对分母上限倍增迭代加深: 上限越紧剪枝越狠, 而几何增长使总代价只比最后一轮大常数倍
        for (i128 Bi = lb;;) {
            const long long B = (long long)Bi;
            if (searchWithBound(rem, den, d, B)) {
                out = g_ans;
                return true;
            }
            if (B >= kMaxDen) break;
            if (B > kMaxDen / 2) Bi = (i128)kMaxDen;   // 最后一轮, 保证覆盖题面上界
            else Bi = (i128)B * 2;
        }
    }
    return false;
}

}  // namespace

int main() {
    long long a = 0, b = 0;
    if (std::scanf("%lld %lld", &a, &b) != 2) return 0;
    if (a <= 0 || b <= 0 || a >= b) return 0;
    std::vector<long long> ans;
    if (!solve(a, b, ans)) return 0;
    for (size_t i = 0; i < ans.size(); ++i) {
        if (i != 0) std::putchar(' ');
        std::printf("%lld", ans[i]);
    }
    std::putchar('\n');
    return 0;
}
