// UOJ #728 【JOISC2022】坏掉的设备 2  —— 双文件通信题（Anna.cpp / Bruno.cpp）
//
// 形态：通信题。附件含 Anna.h + Bruno.h + grader.cpp（两个类各一个 .h）。
// 交付形态：本文件含两份源文件，用下面的切分标记分隔；评测/提交时分别粘贴进
//           “Anna.cpp”“Bruno.cpp”两个编辑器。本文件本身不含 main。
//
// 朴素策略（无题解、公式自推，只用到乱序归并的**多重集合不变量**）：
//   记 Anna 返回 s,t，长度都是 n；u 是 s,t 的乱序归并。则对**任意**归并方式恒有
//     |u| = 2n            (长度不变量)
//     #1(u) = #1(s)+#1(t) (计数不变量)
//   于是 Bruno 只能确定性地拿到二元组 (n, k)，k = #1(u)。反过来 Anna 对任意
//   1 <= n <= m, 0 <= k <= 2n 都可实现（把 k 个 1 分配进 s,t，其余补 0）：
//     #1(s) = min(k, n),  #1(t) = k - min(k, n)
//   故可无损传递的“消息条数”上界恰为  sum_{n=1..m} (2n+1) = m^2 + 2m。
//   m = 2000 ⇒ 容量 2000^2 + 4000 = 4,004,000 个值，覆盖 A <= 4e6（子任务 1、2）。
//
//   编号：P(n) = n^2 + 2n 为前 n 组累计容量，P(0) = 0。A 落在第 n 组当且仅当
//   P(n-1) < A <= P(n)，组内偏移 k = A - P(n-1) - 1 ∈ [0, 2n]。
//   Bruno 反解：n = |u|/2，k = #1(u) ⇒ A = P(n-1) + k + 1。
//   （A = P(n) 对应 k = 2n，即 s = t = 1^n；A = P(n-1)+1 对应 k = 0，全 0。）
//
// 已知边界（见 uoj-728.md）：该策略能且仅能覆盖 A <= 4,004,000；更大的 A 无法在
// 计数不变量下区分（m 上限 2000 时容量硬上限就是 4,004,000），故子任务 3~6 不能过。

// ============================ BEGIN Anna.cpp ============================
#include "Anna.h"
#include <cmath>
#include <utility>
#include <vector>

namespace {

const long long CAP = 4004000LL;  // P(2000)，可表达的最大 A
const long long M = 2000;         // 声明的 m

// floor(sqrt(x))，纯整数，避免浮点误差
long long isqrt_ll(long long x) {
  if (x <= 0) return 0;
  long long r = (long long)std::sqrt((long double)x);
  while (r > 0 && r * r > x) --r;
  while ((r + 1) * (r + 1) <= x) ++r;
  return r;
}

// P(n) = n^2 + 2n
long long P(long long n) { return n * n + 2 * n; }

}  // namespace

int Declare() { return (int)M; }

std::pair<std::vector<int>, std::vector<int> > Anna(long long A) {
  long long n = 1;
  long long k = 0;
  if (A < 1) A = 1;                 // 题面保证 A >= 1；防御性取值，不改变合法性
  if (A > CAP) A = CAP;             // 超出容量时退化为合法长度的答案（仍会被判 WA[5]，
                                    // 但绝不触发 WA[3] 长度越界/崩溃）
  // 求最小 n 使 P(n) >= A ⇔ (n+1)^2 >= A+1
  long long r = isqrt_ll(A + 1);
  if (r * r < A + 1) ++r;           // r = ceil(sqrt(A+1))
  n = r - 1;
  if (n < 1) n = 1;
  while (n > 1 && P(n - 1) >= A) --n;   // 端点校正（自检用，正常不会触发）
  while (P(n) < A) ++n;
  k = A - P(n - 1) - 1;             // 组内偏移 ∈ [0, 2n]

  long long ones_s = k < n ? k : n;      // #1(s)
  long long ones_t = k - ones_s;         // #1(t)
  std::vector<int> s((size_t)n, 0), t((size_t)n, 0);
  for (long long i = 0; i < ones_s; i++) s[(size_t)i] = 1;
  for (long long i = 0; i < ones_t; i++) t[(size_t)i] = 1;
  return std::make_pair(s, t);
}
// ============================= END Anna.cpp =============================

// =========================== BEGIN Bruno.cpp ============================
#include "Bruno.h"
#include <utility>
#include <vector>

namespace {

long long P(long long n) { return n * n + 2 * n; }

}  // namespace

long long Bruno(std::vector<int> u) {
  long long n = (long long)u.size() / 2;  // 长度不变量：|u| = 2|s|
  long long k = 0;
  for (size_t i = 0; i < u.size(); i++)
    if (u[i] == 1) ++k;                   // 计数不变量：#1(u) = #1(s)+#1(t)
  if (n < 1) return 1;                    // 防御：题面保证 |s| >= 1
  return P(n - 1) + k + 1;
}
// ============================ END Bruno.cpp ============================
