// UOJ #161 【清华集训2015】园子里
//
// 模型（先把题目摊平再写码）：
//   站在 i 上时第 i 根柱子的当前高度 = h_i - t_i。
//   可跳目标集合 A_i = { j : h_j <= h_i - t_i }（比较的是“原始高度”，含 j=i）。
//   k_i = |A_i|。若 k_i = 0 则直接跳到地上，记 1 步。
//   E[i] = 1 + (1/k_i) * sum_{j in A_i} E[j]。
//   期望无穷（走不到地 / 可达闭类无出口）则输出 0。
//
// 关键结构：
//   1) t_i > 0 时 h_i - t_i <= h_i - 1 < h_i，故 A_i 只含“原始高度严格更小”的柱子
//      => 按 h 升序处理，t_i > 0 的 E 直接由更低的层算出。
//   2) t_i = 0 时阈值就是 h_i，A_i = { j : h_j <= h_i }，含自身。
//      同一高度 H 上所有 t = 0 的柱子 A_i 完全相同 => 它们的 E 全相等，解一个一元一次方程：
//        E = 1 + (S_less + a*E + S_gt) / T
//      => E = (T + S_less + S_gt) / (T - a)，T = #{h <= H}，a = #{t=0, h=H}，
//         S_less = sum_{h<H} E，(T-a) = #{h<H} + #{t>0, h=H}。
//      分母为 0 <=> H 是最小高度且该高度所有柱子 t=0 => 全体 ∞（自身可跳自己，永远掉不下去）。
//   3) ∞ 的处理：前缀上打 “是否已出现 ∞” 标记。A_i 非空且含 ∞ 者 => E[i] = ∞（无穷 + 有限 / k 仍无穷）。
//      ∞ 不会无脑传染：例如 h=100,t=100 时阈值 0，A_i 空，E=1，与低层的 ∞ 无关。
//
// 复杂度 O(n + maxH)，只用 std::vector + malloc。最大输入 n = 1e6，h <= 1e5。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

char*  g_buf = 0;
size_t g_len = 0;
size_t g_pos = 0;

// 超限保护：题目保证 n <= 1e6、1 <= h_i <= 1e5、0 <= t_i <= h_i。
const int MAXN_LIMIT = 1000000;
const int MAXH_GUARD = 1000000;  // 题面上限 1e5，留 10 倍余量；再超即视为非法输入

void readAll() {
    size_t cap = 1u << 20;
    g_buf = (char*)malloc(cap);
    if (!g_buf) abort();
    for (;;) {
        if (g_len == cap) {
            cap <<= 1;
            char* nb = (char*)realloc(g_buf, cap);
            if (!nb) abort();
            g_buf = nb;
        }
        size_t r = fread(g_buf + g_len, 1, cap - g_len, stdin);
        if (r == 0) break;
        g_len += r;
    }
}

bool nextInt(int& out) {
    while (g_pos < g_len) {
        const char c = g_buf[g_pos];
        if (c >= '0' && c <= '9') break;
        if (c == '-') abort();  // 题面保证 h_i,t_i 非负；出现负号即非法输入
        ++g_pos;
    }
    if (g_pos >= g_len) return false;
    int v = 0;
    while (g_pos < g_len && g_buf[g_pos] >= '0' && g_buf[g_pos] <= '9') {
        v = v * 10 + (int)(g_buf[g_pos] - '0');
        if (v > 1000000000) abort();  // 任何字段都不可能超过 1e9，超了就是非法输入
        ++g_pos;
    }
    out = v;
    return true;
}

const unsigned long long PW6[6] = {100000ULL, 10000ULL, 1000ULL, 100ULL, 10ULL, 1ULL};

// 定点 6 位小数，手写转换（1e6 个数用 snprintf 会拖慢）
char* writeNum(char* p, double d) {
    if (d < 0.0) d = 0.0;
    unsigned long long ip = (unsigned long long)d;
    long double frac = (long double)d - (long double)ip;
    if (frac < 0.0L) frac = 0.0L;
    unsigned long long fr = (unsigned long long)(frac * 1000000.0L + 0.5L);
    if (fr >= 1000000ULL) { fr -= 1000000ULL; ip += 1ULL; }
    char tmp[32];
    int k = 0;
    if (ip == 0) {
        tmp[k++] = '0';
    } else {
        while (ip) { tmp[k++] = (char)('0' + (int)(ip % 10ULL)); ip /= 10ULL; }
    }
    while (k > 0) *p++ = tmp[--k];
    *p++ = '.';
    for (int i = 0; i < 6; ++i) *p++ = (char)('0' + (int)((fr / PW6[i]) % 10ULL));
    return p;
}

}  // namespace

int main() {
    readAll();

    int n = 0;
    if (!nextInt(n)) abort();
    if (n < 1 || n > MAXN_LIMIT) abort();

    std::vector<int> h((size_t)n), t((size_t)n);
    int maxH = 0;
    for (int i = 0; i < n; ++i) {
        int v = 0;
        if (!nextInt(v)) abort();
        if (v < 1) abort();
        h[(size_t)i] = v;
        if (v > maxH) maxH = v;
    }
    for (int i = 0; i < n; ++i) {
        int v = 0;
        if (!nextInt(v)) abort();
        if (v < 0 || v > h[(size_t)i]) abort();
        t[(size_t)i] = v;
    }
    if (maxH > MAXH_GUARD) abort();

    // 按高度挂桶（计数排序思路），O(n)
    std::vector<int> head((size_t)maxH + 2, -1);
    std::vector<int> nxt((size_t)n, -1);
    for (int i = 0; i < n; ++i) {
        size_t hv = (size_t)h[(size_t)i];
        nxt[(size_t)i] = head[hv];
        head[hv] = i;
    }

    std::vector<double> E((size_t)n, 0.0);            // -1 表示无穷
    std::vector<long long> pcnt((size_t)maxH + 2, 0);  // #{h <= v}
    std::vector<long double> psum((size_t)maxH + 2, 0.0L);
    std::vector<char> pinf((size_t)maxH + 2, 0);       // 前缀里是否出现过无穷

    long long cntSoFar = 0;
    long double sumSoFar = 0.0L;
    char infSoFar = 0;

    for (int v = 1; v <= maxH; ++v) {
        const long long lessCnt = cntSoFar;      // #{h < v}
        const long double lessSum = sumSoFar;
        const char lessInf = infSoFar;

        int a = 0, b = 0;                        // a: t=0 个数；b: t>0 个数（同高度 v）
        long double bSum = 0.0L;
        char bInf = 0;

        for (int i = head[(size_t)v]; i != -1; i = nxt[(size_t)i]) {
            if (t[(size_t)i] == 0) { ++a; continue; }
            ++b;
            int X = v - t[(size_t)i];            // <= v-1
            long double val;
            if (X <= 0) {
                val = 1.0L;                      // 阈值 0：没有任何柱子可跳
            } else {
                long long k = pcnt[(size_t)X];    // #{h <= X}
                if (k == 0) val = 1.0L;
                else if (pinf[(size_t)X]) val = -1.0L;
                else val = 1.0L + psum[(size_t)X] / (long double)k;
            }
            E[(size_t)i] = (double)val;
            if (val < 0.0L) bInf = 1; else bSum += val;
        }

        if (a > 0) {
            const long long T = lessCnt + (long long)a + (long long)b;
            const long long den = T - (long long)a;   // = #{h<H} + #{t>0,h=H}
            long double gval;
            if (den == 0 || lessInf || bInf) {
                gval = -1.0L;                         // 同高度 t=0 全体 ∞
            } else {
                gval = ((long double)T + lessSum + bSum) / (long double)den;
            }
            for (int i = head[(size_t)v]; i != -1; i = nxt[(size_t)i])
                if (t[(size_t)i] == 0) E[(size_t)i] = (double)gval;
            if (gval < 0.0L) infSoFar = 1; else sumSoFar += gval * (long double)a;
        }

        cntSoFar += (long long)a + (long long)b;
        if (bInf) infSoFar = 1; else sumSoFar += bSum;

        pcnt[(size_t)v] = cntSoFar;
        psum[(size_t)v] = sumSoFar;
        pinf[(size_t)v] = infSoFar;
    }

    char* out = (char*)malloc((size_t)n * 24 + 64);
    if (!out) abort();
    char* p = out;
    for (int i = 0; i < n; ++i) {
        if (i) *p++ = ' ';
        if (E[(size_t)i] < 0.0) *p++ = '0';
        else p = writeNum(p, E[(size_t)i]);
    }
    *p++ = '\n';
    fwrite(out, 1, (size_t)(p - out), stdout);
    return 0;
}
