// UOJ #731. 【JOISC2022】制作团子 3
// 交互题：实现 void Solve(int N, int M);
//   Query(x) 返回 min_{1<=c<=N} count_c(x)  —— x 中"一流团子串"的最大条数
// 关键事实（自推）：
//   若当前池 S 中每种颜色恰有 k 个（|S| = kN），则对任意 R ⊆ S,
//       Query(S \ R) = k - max_c count_c(R)
//   于是 maxfreq(R) 可查。特别地 对 |A| = hN, A 是"每色 h 个" <=> maxfreq(A) <= h
//   （因为 sum_c count_c(A) = hN 且每色 <= h，N 色 ⇒ 全部恰为 h）。
// 算法：平衡二分。solve(S,k):  k=1 直接 Answer(S)；否则 h=floor(k/2)，
//   按顺序贪心：能塞进 A 就塞（判据 maxfreq(A∪{e}) <= h），得 A 每色恰 h 个、
//   B=S\A 每色恰 k-h 个，分别递归。查询总数 = N * Σ(内部结点 k)，约 N*M*log2(M)。
#include "dango3.h"

#include <algorithm>
#include <vector>

namespace {

int gn, gm;
std::vector<int> qbuf;   // 复用的查询缓冲
std::vector<int> abuf;

void solve(std::vector<int> items, int k) {
  if (k == 1) {
    Answer(items);
    return;
  }
  const int h = k / 2;
  std::vector<int> curB(items);  // items \ A（顺序随意，接受时 swap-pop）
  abuf.clear();
  qbuf.reserve(items.size());
  int p = 0;
  const int target = h * gn;  // |A| 达到 hN 时必为"每色恰 h 个"，可提前收尾
  while (p < (int)curB.size() && (int)abuf.size() < target) {
    const int e = curB[p];
    qbuf.clear();
    for (int i = 0; i < (int)curB.size(); ++i) {
      if (i != p) qbuf.push_back(curB[i]);
    }
    const int mf = k - Query(qbuf);  // maxfreq(curB_before ∪ {e})，curB_before = items\A
    if (mf <= h) {
      abuf.push_back(e);
      curB[p] = curB.back();
      curB.pop_back();
    } else {
      ++p;
    }
  }
  std::vector<int> A(abuf);
  solve(A, h);
  solve(curB, k - h);
}

}  // namespace

void Solve(int N, int M) {
  gn = N;
  gm = M;
  (void)gm;
  std::vector<int> items((size_t)N * M);
  for (int i = 0; i < N * M; ++i) items[i] = i + 1;
  solve(items, M);
}
