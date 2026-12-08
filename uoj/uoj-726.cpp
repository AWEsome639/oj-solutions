// UOJ #726 【JOISC2022】飞机旅行 (Flights) —— 通信题
// 本文件把 Ali.cpp 与 Benjamin.cpp 合在一起方便本地自测；
// 两段标记之间的内容切开即得两份提交文件（互不共享全局变量，可安全分开）。
//
// 路线：欧拉 tour 深度序列 D（长度 2N-1）。Ali 把机场 v 的识别码设成 v 第一次被
// 访问时在 D 中的下标（<= 2N-2 <= 2N+19）。把 D 按 B=14 分块（共 c<=1429 块）。
// Benjamin 把 X、Y 所在的两个块号（不分先后）压成 20 位发回；Ali 据此回信：
//   同块：13 位给出该块内 D 的 +-1 变化，距离可由块内相对深度直接算（公共偏移抵消）。
//   异块：14 位 D[左块右端]-k、14 位 D[右块左端]-k（k 为两边界之间的最小深度），
//         再加两块各 13 位变化模式，共 54 位。
// L2 = 54 ⇒ 子任务 2 得 87-0.5*54 = 60 分；子任务 1 的 L1 = 54 <= 20000 ⇒ 15 分。

//===BEGIN Ali.cpp===
#include "Ali.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>

namespace ali_solver {

const int BLOCK = 14;

int n;
std::vector<std::vector<int> > g;
std::vector<int> depthOf, firstIdx, par, D;

// 13 位的块内变化模式（长度不足 13 的末块右侧补 0；只填 前 L-1 位）
std::string blockPattern(int blk) {
  int la = blk * BLOCK;
  int len = std::min(BLOCK, 2 * n - 1 - la);
  std::string s(BLOCK - 1, '0');
  for (int i = 0; i + 1 < len; i++)
    s[i] = (D[la + i + 1] > D[la + i]) ? '1' : '0';
  return s;
}

std::string bits(int v, int width) {
  std::string s(width, '0');
  for (int i = width - 1; i >= 0; i--) {
    s[i] = char('0' + (v & 1));
    v >>= 1;
  }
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
  std::string T;
  T += bits(D[ra] - k, 14);
  T += bits(D[lb] - k, 14);
  T += blockPattern(a);
  T += blockPattern(b);
  return T;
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

int n, X, Y;
std::string T;

int getBit(int pos) { return T[pos] - '0'; }

int getBits(int pos, int width) {
  int v = 0;
  for (int i = 0; i < width; i++) v = v * 2 + getBit(pos + i);
  return v;
}

// 从 pos 起读 BLOCK-1 位，返回块内相对深度（off[0]=0）
void readOffsets(int pos, int* off) {
  off[0] = 0;
  for (int i = 1; i < BLOCK; i++)
    off[i] = off[i - 1] + (getBit(pos + i - 1) ? 1 : -1);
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
  int a = std::min(blkX, blkY), b = std::max(blkX, blkY);
  int q2 = getBits(0, 14), q3 = getBits(14, 14);
  assert(0 <= q2 && q2 <= 10000 && 0 <= q3 && q3 <= 10000);
  int offA[BLOCK], offB[BLOCK];
  readOffsets(28, offA);
  readOffsets(41, offB);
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
