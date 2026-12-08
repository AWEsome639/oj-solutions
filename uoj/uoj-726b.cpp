// UOJ #726 【JOISC2022】飞机旅行 (Flights) —— 通信题，B 版（uoj-726b）
// 本文件把 Ali.cpp 与 Benjamin.cpp 合在一起方便本地自测；
// 两段标记之间的内容切开即得两份提交文件（互不共享全局变量，可安全分开）。
//
// 路线不变：欧拉 tour 深度序列 D（长度 2N-1）。Ali 把机场 v 的识别码设成 v 第一次被
// 访问时在 D 中的下标（<= 2N-2 <= 2N+19）。把 D 按 B=14 分块（共 c<=1429 块）。
// Benjamin 把 X、Y 所在的两个块号（不分先后）压成 20 位发回；Ali 据此回信。
//
// B 版改动（唯一改动点）：异块回信从「定长 54 位」改成「变长压缩编码」。
//   Bob 侧已知 blkX、blkY，故「同块 / 异块」由他自己判定，不需要前缀位。
//     同块：13 位块内变化模式（不变）。
//     异块：把 (q2, q3, patA, patB) 四元组压成一个整数
//           I = ((q2*10000 + q3)*2^13 + patA)*2^13 + patB，v = I+1，
//           v ∈ [1, 10^8 * 2^26]（q2,q3 <= N-1 <= 9999）。
//           再用「长度即码长」的枚举（长度 1..l 的串共 2^{l+1}-2 个）写出去：
//           v 落在长度 k 的段里 ⇔ 2^k-2 < v <= 2^{k+1}-2。
//           需要 2^{l+1}-2 >= 10^8*2^26 = 6.7108864e15 ⇒ l >= 52。
//   故最大长度 54 -> 52（子任务 2 从 87-27=60 变 87-26=61）。
//   实测：q2 <= D[14a+13] <= N-1、q3 <= D[14b] <= N-1，两位宽都 <= 9999；
//         且 |SendA| 最小值 >= 1（同块恒 13，异块 k >= 1）满足 [1,300000]。
//
// L = |Ali 的信| 的最大值。子任务 2 分档（题面）：L<=24 → 85；25..44 → 109-L；
// 45..70 → 87-0.5L；71..1400 → 52-35log10(L/70)。子任务 1：L<=20000 → 15。

//===BEGIN Ali.cpp===
#include "Ali.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>

namespace ali_solver {

const int BLOCK = 14;
const int PATBITS = BLOCK - 1;      // 13
const int PATPOW = 1 << PATBITS;    // 8192
const int QCAP = 10000;             // q2,q3 <= N-1 <= 9999

int n;
std::vector<std::vector<int> > g;
std::vector<int> depthOf, firstIdx, par, D;

// 13 位的块内变化模式（长度不足 13 的末块右侧补 0）
std::string blockPattern(int blk) {
  int la = blk * BLOCK;
  int len = std::min(BLOCK, 2 * n - 1 - la);
  std::string s(PATBITS, '0');
  for (int i = 0; i + 1 < len; i++)
    s[i] = (D[la + i + 1] > D[la + i]) ? '1' : '0';
  return s;
}

// 同上的整数值：第 i 位（i=0..12）放在 bit (12-i)
int patternValue(int blk) {
  int la = blk * BLOCK;
  int len = std::min(BLOCK, 2 * n - 1 - la);
  int v = 0;
  for (int i = 0; i + 1 < len; i++)
    if (D[la + i + 1] > D[la + i]) v |= (1 << (BLOCK - 2 - i));
  return v;
}

std::string bits(int v, int width) {
  std::string s(width, '0');
  for (int i = width - 1; i >= 0; i--) {
    s[i] = char('0' + (v & 1));
    v >>= 1;
  }
  return s;
}

// 变长编码：把 v ∈ [1, 2^61] 写成「第 v 个串」（按长度优先、同长按字典序）。
// 长度 1..l 的串恰有 2^{l+1}-2 个。
std::string encodeVar(unsigned long long v) {
  int len = 1;
  while (len < 60 && ((1ULL << (len + 1)) - 2ULL) < v) len++;
  unsigned long long base = (1ULL << len) - 2ULL;   // 长度 <= len-1 的串数
  unsigned long long code = v - base - 1ULL;        // ∈ [0, 2^len)
  std::string s(len, '0');
  for (int i = len - 1; i >= 0; i--) { s[i] = char('0' + (int)(code & 1ULL)); code >>= 1; }
  return s;
}

}  // namespace ali_solver

void Init(int N, std::vector<int> U, std::vector<int> V) {
  using namespace ali_solver;
  n = N;
  g.assign(n, std::vector<int>());
  for (int i = 0; i < (int)U.size(); i++) {
    g[U[i]].push_back(V[i]);
    g[V[i]].push_back(U[i]);
  }
  depthOf.assign(n, 0);
  firstIdx.assign(n, -1);
  par.assign(n, -1);
  D.assign(2 * n - 1, 0);
  std::vector<int> iter(n, 0), st;
  st.push_back(0);
  firstIdx[0] = 0;
  int cur = 0;
  while (!st.empty()) {
    int v = st.back();
    if (iter[v] == (int)g[v].size()) {
      st.pop_back();
      if (!st.empty()) { cur++; D[cur] = depthOf[st.back()]; }
      continue;
    }
    int u = g[v][iter[v]++];
    if (u == par[v]) continue;
    par[u] = v;
    depthOf[u] = depthOf[v] + 1;
    cur++;
    D[cur] = depthOf[u];
    firstIdx[u] = cur;
    st.push_back(u);
  }
  assert(cur == 2 * n - 2);
  assert((int)D.size() == 2 * n - 1);
  for (int v = 0; v < n; v++) { assert(0 <= firstIdx[v] && firstIdx[v] <= 2 * n + 19); SetID(v, firstIdx[v]); }
}

std::string SendA(std::string S) {
  using namespace ali_solver;
  int idx = 0;
  for (int i = 0; i < (int)S.size(); i++) idx = idx * 2 + (S[i] - '0');
  // 三角解码：idx = b*(b+1)/2 + a, a <= b
  int b = 0;
  while ((long long)(b + 1) * (b + 2) / 2 <= idx) b++;
  int a = idx - b * (b + 1) / 2;
  assert(0 <= a && a <= b);
  if (a == b) return blockPattern(a);
  int ra = a * BLOCK + BLOCK - 1;  // 左块右端（a<b ⇒ 左块必为满块）
  int lb = b * BLOCK;              // 右块左端
  int k = D[ra];
  for (int i = ra; i <= lb; i++) k = std::min(k, D[i]);
  int q2 = D[ra] - k, q3 = D[lb] - k;
  assert(0 <= q2 && q2 < QCAP && 0 <= q3 && q3 < QCAP);
  int pa = patternValue(a), pb = patternValue(b);
  long long I = (((long long)q2 * QCAP + q3) * PATPOW + pa) * PATPOW + pb;
  return encodeVar((unsigned long long)I + 1ULL);
}
//===END Ali.cpp===

//===BEGIN Benjamin.cpp===
#include "Benjamin.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>

namespace ben_solver {

const int BLOCK = 14;
const int PATBITS = BLOCK - 1;      // 13
const int PATPOW = 1 << PATBITS;    // 8192
const int QCAP = 10000;

int n, X, Y;
std::string T;

int getBit(int pos) { return T[pos] - '0'; }

// 变长解码：长度 k 的串 ⇒ 段 [2^k-2, 2^{k+1}-2] 中的第 (code+1) 个
unsigned long long decodeVar() {
  int len = (int)T.size();
  unsigned long long code = 0;
  for (int i = 0; i < len; i++) code = code * 2ULL + (unsigned long long)(T[i] - '0');
  return ((1ULL << len) - 1ULL) + code;   // = (2^len - 2) + code + 1
}

// 从 pos 起读 BLOCK-1 位，返回块内相对深度（off[0]=0）
void readOffsets(int pos, int* off) {
  off[0] = 0;
  for (int i = 1; i < BLOCK; i++)
    off[i] = off[i - 1] + (getBit(pos + i - 1) ? 1 : -1);
}

// 从 13 位整数值展开块内相对深度
void expandOffsets(int pat, int* off) {
  off[0] = 0;
  for (int i = 1; i < BLOCK; i++)
    off[i] = off[i - 1] + (((pat >> (BLOCK - 2 - (i - 1))) & 1) ? 1 : -1);
}

}  // namespace ben_solver

std::string SendB(int N, int X, int Y) {
  using namespace ben_solver;
  n = N; ::ben_solver::X = X; ::ben_solver::Y = Y;
  int a = X / BLOCK, b = Y / BLOCK;
  if (a > b) std::swap(a, b);
  long long idx = (long long)b * (b + 1) / 2 + a;
  std::string s(20, '0');
  for (int i = 19; i >= 0; i--) { s[i] = char('0' + (idx & 1)); idx >>= 1; }
  return s;
}

int Answer(std::string TT) {
  using namespace ben_solver;
  T = TT;
  int blkX = X / BLOCK, blkY = Y / BLOCK;
  if (blkX == blkY) {
    int off[BLOCK];
    readOffsets(0, off);
    int base = blkX * BLOCK;
    int lo = std::min(X, Y) - base, hi = std::max(X, Y) - base;
    int mn = off[lo];
    for (int i = lo; i <= hi; i++) mn = std::min(mn, off[i]);
    return (off[X - base] - mn) + (off[Y - base] - mn);
  }
  // 异块：解出 (q2, q3, patA, patB)
  assert(!T.empty());
  unsigned long long v = decodeVar();
  long long I = (long long)(v - 1ULL);
  int pb = (int)(I % PATPOW); I /= PATPOW;
  int pa = (int)(I % PATPOW); I /= PATPOW;
  int q3 = (int)(I % QCAP); I /= QCAP;
  int q2 = (int)I;
  assert(0 <= q2 && q2 < QCAP && 0 <= q3 && q3 < QCAP);
  int offA[BLOCK], offB[BLOCK];
  expandOffsets(pa, offA);
  expandOffsets(pb, offB);
  int a = std::min(blkX, blkY), b = std::max(blkX, blkY);
  int left = std::min(X, Y), right = std::max(X, Y);
  int la = a * BLOCK, lb = b * BLOCK;
  // k 是两块边界间的最小深度；下面所有量都减掉 k，k 自然消掉。
  int dx = q2 - offA[BLOCK - 1] + offA[left - la];       // D[left]-k
  int dy = q3 + offB[right - lb];                        // D[right]-k
  int minA = offA[left - la];
  for (int i = left - la; i < BLOCK; i++) minA = std::min(minA, offA[i]);
  int minB = offB[0];
  for (int i = 0; i <= right - lb; i++) minB = std::min(minB, offB[i]);
  int mk = std::min(0, std::min(q2 - offA[BLOCK - 1] + minA, q3 + minB));  // m-k
  return dx + dy - 2 * mk;
}
//===END Benjamin.cpp===
