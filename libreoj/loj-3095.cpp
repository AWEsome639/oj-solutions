// LibreOJ #3095 「SNOI2019」字符串
// 题意：给出长度为 n 的小写串 a。设 s_i 为删掉 a_i 后的串，按字典序把 s_1..s_n 升序排序，
//       相等的串编号小的在前。输出排序后的编号序列。
//
// ============================ 推导与正确性自证 ============================
// 下标一律 1-indexed。s_i = a[1..i-1] + a[i+1..n]。
//
// 【引理 1】任取 i < j，s_i 与 s_j 的字典序由区间 [i, j-1] 上第一个“变化点”决定：
//     - k < i：  s_i[k] = a[k]     ，s_j[k] = a[k]      —— 相同
//     - i<=k<j： s_i[k] = a[k+1]（i 被删，前缀短一位，a[k+1] 左移到此位）
//                s_j[k] = a[k]  （j 还没删到，前 j-1 位原样）
//     - k >= j： s_i[k] = a[k+1]   ，s_j[k] = a[k+1]    —— 相同
//   所以两串在 [i, j-1] 之外逐位相同，不同只可能出现在 [i, j-1]；
//   设 k0 = min{ k in [i, j-1] : a[k] != a[k+1] }（存在时），则
//        s_i < s_j  <=>  a[k0+1] < a[k0]   （该处字符是“下降”）
//        s_i > s_j  <=>  a[k0+1] > a[k0]   （该处字符是“上升”）
//   若 [i, j-1] 内 a[k] 恒等于 a[k+1]（即 a[i..j] 全同），则中段也逐位相同，
//   由上面三段可知两串完全相同；按题意此时编号小的（i）在前。
//   （注意：不需要再比较中段之后的内容 —— 因为两串在 j 之后又重合了。）
//
// 【引理 2】把 a 压成极大等字符段 R_1..R_m，段字符 c_1..c_m。相邻段字符必不同
//   （否则两段可合并，与“极大”矛盾）。
//   (a) 同段内 i<j：a[i..j] 全同 => s_i == s_j => 段内按编号升序输出。
//   (b) 跨段 t<u，i in R_t，j in R_u：区间 [i, j-1] 内第一个变化点只能是
//       R_t 的右边界 e_t（i..e_t 全同，而 e_t+1 处字符不同；R_t 之后的变化点都在
//       更右侧）。该点字符比较是 c_t 与 c_{t+1}，与 i 在段内位置无关，也与 u 无关。故
//           c_{t+1} < c_t  =>  整个 R_t 的所有 s 都小于所有更右段的所有 s
//           c_{t+1} > c_t  =>  整个 R_t 的所有 s 都大于所有更右段的所有 s
//
// 【算法】段间构成全序：以最右段 R_m 为基，t 从 m-1 递减到 1，
//   若 c_{t+1} < c_t（下降）把整段 R_t 放到当前序列最前，否则放到最后。
//   正确性：
//     · 引理 2(b) 说 R_t 与“所有更右段”的相对次序只由 c_{t+1} 与 c_t 决定，
//       所以“放最前/放最后”恰好实现该关系（当前序列正是 R_{t+1..m} 的合法次序）；
//     · 之后处理的 t' < t 只会插到两端，不改变已有元素的相对次序，故归纳成立；
//     · 于是最终次序满足：对任意 t1<t2，R_{t1} 在 R_{t2} 之前 <=> c_{t1+1}<c_{t1}，
//       与引理 2(b) 完全一致 => 段间是全序（比较关系传递、无环）。
//     · 引理 2(a) 再补上段内编号升序（含“相等串编号小者在前”的 tie 规则）。
//   => 输出即题目要求的唯一排序。
//
// 复杂度：O(n) 时间（求段 + 两端插入 + 输出各一遍），O(n) 空间（m <= n）。
// 定长缓冲读入、std::string 输出，n = 10^6 时约 7 MB 输出，安全。
// 未使用任何 C++17 设施（无 std::gcd/clamp/optional）。
// 【实现说明】用两条 vector 代替 std::deque：插入顺序已知，
//   前插集合在输出时逆序、后插集合正序，避免 deque 的额外常数。
// =========================================================================
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[1000005];
    if (scanf("%s", buf) != 1) return 0;
    if (n <= 0) return 0;

    // 压缩成极大等字符段：st[t]..en[t] 闭区间，段字符 ch[t]
    vector<int> st, en;
    vector<char> ch;
    st.reserve(n); en.reserve(n); ch.reserve(n);
    for (int i = 0; i < n; ) {
        int j = i;
        while (j + 1 < n && buf[j + 1] == buf[i]) ++j;
        st.push_back(i);
        en.push_back(j);
        ch.push_back(buf[i]);
        i = j + 1;
    }
    int m = (int)st.size();

    // 前插集合（下降段，输出时逆序）与后插集合（上升段，输出时正序）
    vector<int> front, back;
    front.reserve(m); back.reserve(m);
    back.push_back(m - 1);                       // 以最右段为基
    for (int t = m - 2; t >= 0; --t) {
        if (ch[t + 1] < ch[t]) front.push_back(t);  // 下降：R_t 排在所有更右段之前
        else                   back.push_back(t);   // 上升：R_t 排在所有更右段之后
    }

    string out;
    out.reserve((size_t)n * 8);
    auto emit = [&](int t) {
        for (int p = st[t]; p <= en[t]; ++p) {
            int v = p + 1;
            char tmp[12];
            int len = 0;
            if (v == 0) tmp[len++] = '0';
            while (v > 0) { tmp[len++] = (char)('0' + v % 10); v /= 10; }
            while (len > 0) out.push_back(tmp[--len]);
            out.push_back(' ');
        }
    };
    for (int k = (int)front.size() - 1; k >= 0; --k) emit(front[k]);
    for (size_t k = 0; k < back.size(); ++k)          emit(back[k]);
    if (!out.empty()) out.back() = '\n';
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
