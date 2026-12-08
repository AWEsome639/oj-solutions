// ============================================================================
// LibreOJ #129. Lyndon 分解 —— 模板题
// 题目页: https://loj.ac/p/129
// 输入: 一行，长度 n 的字符串 s（大小写英文字母或数字），1 <= n <= 2^20。
// 输出: 一行，Lyndon 分解各段的右端点位置（1-based，升序）。
// 字符序: ASCII（'0'-'9' < 'A'-'Z' < 'a'-'z'）；样例 3 "azAZ0129" => 2 4 8。
// 算法: Duval (1983)，O(n) 时间，O(1) 辅助空间（不计输入/输出缓冲）。
// 本地编译: g++ -std=c++14 -O2 -Wall -Wextra -I/tmp/gshim -o /tmp/loj129 loj-129.cpp
// ============================================================================
//
// 〇、定义与定理
//   Lyndon 词 w: 对 w 的每个非空真后缀 u 都有 w < u（ASCII 字典序）。
//     例: "a" "ab" "0129" 是；"aa" "ba" "aba" 不是。
//   CFL 定理(Chen-Fox-Lyndon): 任意串 s 存在唯一分解
//       s = w_1 w_2 ... w_m, 每个 w_i 是 Lyndon 词, 且 w_1 >= w_2 >= ... >= w_m.
//   所以本题答案唯一，算法正确 <=> 输出恰好是这个分解。
//
// 一、Duval 的扫描状态与循环不变式（对应代码里的两重 while）
//   记 s[i, j) 为下标区间 [i, j) 的子串。
//
//   外层不变式 O（每次进入 while (i < n) 时成立）:
//     s[0, i) 已被切成若干 Lyndon 词，且这段切法就是整个串 CFL 分解的前
//     若干项 —— 即已切出的部分此后不会再变。
//
//   内层不变式 I（每次求值 while (j < n && s[k] <= s[j]) 时成立）:
//     令 p = j - k (p >= 1)，w = s[i, i+p)，L = j - i，则
//       (1) w 是 Lyndon 词；
//       (2) s[i, j) = w^q v，其中 v 是 w 的真前缀（可为空），q = floor(L/p) >= 1；
//       (3) s[k] = w[(L-p) mod p] = w[L mod p]，
//           即 s[k] 是「v 之后本该出现的那个字符」（利用整块的 p-周期性）。
//     初始: j = i+1, k = i, p = 1, w = s[i] 单字符（必为 Lyndon 词），
//           L = 1, q = 1, v 为空，不变式成立。
//
//   内层每次迭代读入 s[j]（j < n），拿 s[k] 与 s[j] 比：
//     (a) s[k] == s[j]: v 延长一个字符；++j、++k 后 p 不变，(2)(3) 保持。
//     (b) s[k] <  s[j]: 在 v 之后接 s[j]，首个不同 |v| 位比 w 大，于是
//         「整块再接上这个字符」自身成为新的 Lyndon 词：令 k = i、++j，
//         则新 p = j - i 恰等于块长，即 q = 1、v 空、w' = s[i, j)，
//         (1)(2)(3) 重新成立。
//     (c) s[k] >  s[j] 或 j == n: 退出内层，进入第二节的切分。
//
//   引理 L（(b) 与切分的依据）:
//     若 w 是 Lyndon 词、v 是 w 的真前缀、字符 c > w[|v|]，
//     则对任意 r >= 0，w^r v c 是 Lyndon 词；
//     反之若 c < w[|v|]（或串在此结束），则以 w^r v 开头、比 w 更长的
//     任何串都不是 Lyndon 词。
//   理由: Lyndon 词无 border（否则 border 同时是真前缀与真后缀，会既小于
//     又不小于 w，矛盾），故任何错位比较的首个不同都落在 w 的某个旋转内，
//     而 w 小于自己的所有旋转（这正等价于 w 是 Lyndon 词）；v c 与 w 的
//     首个不同发生在 |v| 位，c 比 w[|v|] 大还是小决定整体"更大/更小"。
//
// 二、切分：内层退出后为什么可以切出 q 个 w
//   退出时 L = j - i，p = j - k，r = L mod p，s[i, j) = w^q v，|v| = r。
//   若 j == n 则串结束；否则 s[k] > s[j]，由 (3) 即 c = s[j] < w[r]，
//   两者都命中引理 L 的"反之"条件：以 w 开头的更长前缀都不是 Lyndon 词。
//   再用「CFL 分解的第一个词 = 串的最长 Lyndon 前缀」：
//     若第一个词 f 不是最长，设最长 Lyndon 前缀 X = f·Y；X 自身是 Lyndon
//     词，它的 CFL 分解只能是它自己；但把 X 按 s 的分解切开至少得到两个
//     Lyndon 词且不增，与分解唯一性矛盾。
//   所以第一个词就是 w。切掉 w 后剩下的 w^{q-1} v 形状不变，同理再切，
//   共切 q = floor(L/p) 个 w —— 这就是 while (i <= k) { i += p; } 恰好
//   循环 q 次（k - i = L - p，floor((L-p)/p) + 1 = floor(L/p)）。
//   切完 s[0, i) 的切法确定，回到外层不变式 O。
//
// 三、为什么总时间是 O(n)（本算法的关键，表面看像 O(n^2)）
//   一个阶段（外层一次迭代）从 j = i+1 扫到 j_end，内层迭代 L-1 次
//   （L = j_end - i），而 i 前进 prog = p * floor(L/p) = L - (L mod p)。
//   因为 1 <= p <= L（p = j - k 且 k >= i），只有两种可能：
//     * p <= L/2:  prog = L - (L mod p) >= L - (p-1) > L/2;
//     * p >  L/2:  L mod p = L - p，prog = p > L/2.
//   即 prog > L/2：扫 L 个字符至少"定案" L/2 个。i 单调不减，各阶段
//   prog 之和 <= n，故内层总迭代 < 2n；每次切词 O(1)，词数 <= n。
//   合计 O(n)。直观说：i 前进得少（p 小、余数大）时 L 必然也小，扫描本身
//   便宜；扫得远时 i 一定前进得多 —— 扫描量被"定案量"线性摊还掉。
//
// 四、实现细节
//   * 整个 stdin 一次 fread 进 vector 再取第一段非空白字符：不设固定 char
//     数组，杜绝"超长输入静默截断"。
//   * 手写输出缓冲 + 整数转字符，避免 1e6 次 printf；输出天然升序。
//   * 下标用 int（n <= 2^20 < 2^31）；没有对变量移位，不碰
//     "int >> b 且 b >= 32 是 UB" 的坑；不做任何 clamp，越界即 bug。
// ============================================================================

#include <bits/stdc++.h>

int main() {
    // ---------------------------- 读入 ----------------------------
    std::vector<unsigned char> raw;
    {
        char buf[1 << 16];
        size_t got;
        while ((got = std::fread(buf, 1, sizeof buf, stdin)) > 0)
            raw.insert(raw.end(), buf, buf + got);
    }
    size_t beg = 0;
    while (beg < raw.size() && std::isspace(raw[beg])) ++beg;  // raw 元素是 unsigned char，isspace 安全
    size_t end = beg;
    while (end < raw.size() && !std::isspace(raw[end])) ++end;
    const int n = static_cast<int>(end - beg);
    const unsigned char* s = raw.data() + beg;  // s[0, n)

    // ------------------------- 输出缓冲 -------------------------
    static char obuf[1 << 23];  // 8 MiB，足够装 2^20 个端点中的绝大部分
    const size_t OCAP = sizeof obuf;
    size_t olen = 0;
    auto flush = [&]() {
        if (olen) {
            std::fwrite(obuf, 1, olen, stdout);
            olen = 0;
        }
    };

    // --------------------------- Duval ---------------------------
    int i = 0;          // 已定案前缀的右端（外层不变式 O）
    bool first = true;  // 输出分隔符
    while (i < n) {
        int j = i + 1;  // 扫描前沿
        int k = i;      // 内层不变式 I：p = j - k，s[k] 是"本应出现的字符"
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;  // 情形 (b)：整块升级为新的 Lyndon 词
            else ++k;                // 情形 (a)：沿周期前进
            ++j;
        }
        const int p = j - k;  // 当前 Lyndon 词 w = s[i, i+p) 的长度
        while (i <= k) {      // 切出 q = floor(L/p) 个 w
            i += p;           // i 同时就是 1-based 的右端点
            if (olen + 16 > OCAP) flush();
            if (!first) obuf[olen++] = ' ';
            first = false;
            char tmp[16];
            int m = 0, x = i;
            do {
                tmp[m++] = char('0' + x % 10);
                x /= 10;
            } while (x > 0);
            while (m > 0) obuf[olen++] = tmp[--m];
        }
    }
    if (olen + 1 > OCAP) flush();
    obuf[olen++] = '\n';
    flush();
    return 0;
}
