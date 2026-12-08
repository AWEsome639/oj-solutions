// UOJ #726 【JOISC2022】飞机旅行 (Flights) —— 通信题，E 版（uoj-726e）
// 本文件把 Ali.cpp 与 Benjamin.cpp 合在一起方便本地自测；
// 两段标记之间的内容切开即得两份提交文件（互不共享全局变量，可安全分开）。
//
// E 版 = D 版的路线换成「M = 8 连通树分块」，参数由上一轮 DP 钉死：
//
// 1) 划分：树形背包 dp[v][s]（s = 含 v 的开块大小 1..8），每个孩子要么并进来、要么封闭。
//    最少块数 c ≤ 1425（N = 10000 的 238 棵度 ≤ 3 对抗树实测；M=7 会到 1667 > 1447 ⇒ 必失败）。
// 2) 编号：块内规范先序 rank（孩子按规范串排序），SetID(v) = 8·blk(v) + rank(v) ≤ 8·1425+7 = 11407
//    ≤ 2N+19 = 20019 ✓（题面不要求识别码互不相同）。
// 3) Benjamin 只拿到 ID(x)、ID(y) ⇒ 它知道 (blk, rank) 四元组；把块号对 (a,b)（a ≤ b）
//    压成三角 SB = b(b+1)/2 + a ≤ 1425·1426/2 = 1,016,025 ≤ 2^20，恰好 20 位发回。
// 4) Ali 按 (a,b) 三情形回信，三个码域混排成一个整数再套「长度即码长」变长编码：
//      情形 1（同块 a = b）        : shape(a) ∈ [0,93)                              93
//      情形 2（块树上互不祖先）    : shape(a) × shape(b) × D = dist(rA,rB) ≤ 9999   93²·10⁴
//      情形 3（a 的块是 b 的祖先块）: shape(a) × rank(w) × shape(b) × D' = dist(w,rB) 744·93·10⁴
//    总数 93 + 86,481,351 + 691,850,808 = 778,332,252 ≤ 2^30 ⇒ 变长上界 L = 29。
//
// 正确性（两块之间只需一个加数，因为 LCA 一定在「块外」那一侧）：
//   情形 2：块 a、b 互不祖先 ⇒ LCA(x,y) = LCA(rA,rB) 严格高于 rA、rB
//           ⇒ dist(x,y) = u(x) + dist(rA,rB) + u(y)
//   情形 3：a 的块是 b 的块的祖先 ⇒ LCA(x,y) 落在块 a 内、且在 rB 的祖先链上
//           ⇒ 令 w = 块 a 里通往 b 的那个出口顶点（w = par(r_D)，D 是 a 通往 b 的第一个孩子块）
//           ⇒ dist(x,y) = dist(x,w) + dist(w,rB) + u(y)
//   情形 1：块形态唯一决定块内全部点对距离。
//   其中 u(x) = x 在块内的深度（= 到块根的距离），由 shape 与 rank 唯一确定。
//
// 度 ≤ 3 ⇒ 块内每点孩子 ≤ 2 ⇒ 块的形态是「≤ 8 顶点、每点 ≤ 2 孩子的无序有根树」，
// 计 93 个（1,1,2,3,6,11,23,46；累计 1,2,4,7,13,24,47,93），规范串 = "(" + 已排序孩子 + ")"。
//
// L = |Ali 的信| 的最大值。子任务 2 分档（题面）：L ≤ 24 → 85；25..44 → 109−L；
// 45..70 → 87−0.5L；71..1400 → 52−35log10(L/70)。子任务 1：L ≤ 20000 → 15。⇒ L = 29 给 95 分。

//===BEGIN Ali.cpp===
#include "Ali.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>

namespace ali_solver {

const int M = 8;                 // 块大小上限
const int QC = 10000;            // 距离域：dist <= N-1 <= 9999
const long long BASE2 = 93LL;                        // 情形 1 的码量
const long long BASE3 = 93LL + 93LL * 93LL * QC;     // 情形 2 之后
const long long CODEMAX = BASE3 + 744LL * 93LL * QC; // 778,332,252 <= 2^30

int n;
std::vector<std::vector<int> > g;
std::vector<int> par, dep, orderV;
std::vector<std::vector<int> > kids;
std::vector<std::vector<int> > dpT;
std::vector<int> curSz;
std::vector<std::vector<char> > merged;
std::vector<int> blkIndex, rankOf, shapeOf, topOf, parBlk;
int numBlocks;

// ---------- 93 个规范形态（≤ 8 顶点、每点 ≤ 2 孩子、无序 ⇒ 规范串排序） ----------
std::vector<std::string> genOfSize(int m) {
  std::vector<std::string> res;
  if (m <= 0) return res;
  if (m == 1) { res.push_back("()"); return res; }
  {
    std::vector<std::string> a = genOfSize(m - 1);
    for (size_t i = 0; i < a.size(); i++) res.push_back("(" + a[i] + ")");
  }
  for (int i = 1; 2 * i <= m - 1; i++) {
    int j = m - 1 - i;
    std::vector<std::string> A = genOfSize(i), B = genOfSize(j);
    for (size_t x = 0; x < A.size(); x++)
      for (size_t y = 0; y < B.size(); y++) {
        if (i == j && A[x] > B[y]) continue;  // 同尺寸只取无序对
        std::string s1 = A[x], s2 = B[y];
        if (s2 < s1) std::swap(s1, s2);
        res.push_back("(" + s1 + s2 + ")");
      }
  }
  return res;
}

const std::vector<std::string>& shapeTable() {
  static std::vector<std::string> tbl;
  if (tbl.empty()) {
    for (int m = 1; m <= M; m++) {
      std::vector<std::string> v = genOfSize(m);
      tbl.insert(tbl.end(), v.begin(), v.end());
    }
    std::sort(tbl.begin(), tbl.end());
    tbl.erase(std::unique(tbl.begin(), tbl.end()), tbl.end());
  }
  return tbl;
}

int shapeIndex(const std::string& s) {
  const std::vector<std::string>& t = shapeTable();
  assert(t.size() == 93);
  int i = (int)(std::lower_bound(t.begin(), t.end(), s) - t.begin());
  assert(i < (int)t.size());
  assert(t[i] == s);
  return i;
}

// ---------- 块内规范串 / 规范先序编号 ----------
std::string canonStr(int v, int p) {
  std::vector<std::string> ks;
  for (size_t i = 0; i < g[v].size(); i++) {
    int u = g[v][i];
    if (u == p || blkIndex[u] != blkIndex[v]) continue;
    ks.push_back(canonStr(u, v));
  }
  std::sort(ks.begin(), ks.end());
  std::string s = "(";
  for (size_t i = 0; i < ks.size(); i++) s += ks[i];
  s += ")";
  return s;
}

void assignRanks(int v, int p, int& cnt) {
  rankOf[v] = cnt++;
  std::vector<std::pair<std::string, int> > ks;
  for (size_t i = 0; i < g[v].size(); i++) {
    int u = g[v][i];
    if (u == p || blkIndex[u] != blkIndex[v]) continue;
    ks.push_back(std::make_pair(canonStr(u, v), u));
  }
  std::sort(ks.begin(), ks.end());
  for (size_t i = 0; i < ks.size(); i++) assignRanks(ks[i].second, v, cnt);
}

int lcaVertex(int u, int v) {
  while (dep[u] > dep[v]) u = par[u];
  while (dep[v] > dep[u]) v = par[v];
  while (u != v) { u = par[u]; v = par[v]; }
  return u;
}

int distVertex(int u, int v) {
  int w = lcaVertex(u, v);
  return dep[u] + dep[v] - 2 * dep[w];
}

// 「长度即码长」变长编码：v ∈ [1, 2^60] 写成第 v 个串；长度 1..l 的串恰 2^{l+1}-2 个。
std::string encodeVar(unsigned long long v) {
  int len = 1;
  while (len < 60 && ((1ULL << (len + 1)) - 2ULL) < v) len++;
  unsigned long long base = (1ULL << len) - 2ULL;
  unsigned long long code = v - base - 1ULL;
  std::string s(len, '0');
  for (int i = len - 1; i >= 0; i--) { s[i] = char('0' + (int)(code & 1ULL)); code >>= 1; }
  return s;
}

const int INF = 1000000000;

}  // namespace ali_solver

void Init(int N, std::vector<int> U, std::vector<int> V) {
  using namespace ali_solver;
  n = N;
  g.assign(n, std::vector<int>());
  for (size_t i = 0; i < U.size(); i++) {
    g[U[i]].push_back(V[i]);
    g[V[i]].push_back(U[i]);
  }
  assert((int)U.size() == n - 1);

  // 以 0 为根做迭代 DFS：par / dep / 序 / 孩子表（parents 一定排在 children 前面）
  par.assign(n, -1);
  dep.assign(n, 0);
  kids.assign(n, std::vector<int>());
  orderV.clear();
  // 根取叶子：度 <= 3 时非根顶点在块内孩子 <= deg-1 <= 2；根若是内部点会有 3 个孩子，
  // 那要多出「3 孩子形态」把 93 撑过 128（多 1 位 ⇒ 掉分），故把根钉在最叶子处（度 1 ⇒ 1 孩子）。
  int rootV = 0;
  for (int v = 1; v < n; v++)
    if (g[v].size() < g[rootV].size()) rootV = v;
  assert(g[rootV].size() <= 1);
  std::vector<char> seen(n, 0);
  std::vector<int> st;
  st.push_back(rootV);
  seen[rootV] = 1;
  while (!st.empty()) {
    int v = st.back();
    st.pop_back();
    orderV.push_back(v);
    for (size_t i = 0; i < g[v].size(); i++) {
      int u = g[v][i];
      if (seen[u]) continue;
      seen[u] = 1;
      par[u] = v;
      dep[u] = dep[v] + 1;
      kids[v].push_back(u);
      st.push_back(u);
    }
  }
  assert((int)orderV.size() == n);
  const int rt = orderV[0];

  // ---------- 树形背包：最少「≤ M 顶点连通块」数 ----------
  dpT.assign(n, std::vector<int>(M + 1, INF));
  for (int oi = n - 1; oi >= 0; oi--) {
    int v = orderV[oi];
    std::vector<int> cur(M + 1, INF);
    cur[1] = 0;
    for (size_t ci = 0; ci < kids[v].size(); ci++) {
      int c = kids[v][ci];
      int bestC = INF;
      for (int t = 1; t <= M; t++) bestC = std::min(bestC, dpT[c][t]);
      std::vector<int> nxt(M + 1, INF);
      for (int s = 1; s <= M; s++) {
        if (cur[s] >= INF) continue;
        if (bestC < INF) nxt[s] = std::min(nxt[s], cur[s] + bestC + 1);   // 封闭孩子块
        for (int t = 1; s + t <= M; t++)                                  // 并进开块
          if (dpT[c][t] < INF) nxt[s + t] = std::min(nxt[s + t], cur[s] + dpT[c][t]);
      }
      cur.swap(nxt);
    }
    for (int s = 1; s <= M; s++) dpT[v][s] = cur[s];
  }
  int bestS = -1, bestBlocks = INF;
  for (int s = 1; s <= M; s++) {
    if (dpT[rt][s] >= INF) continue;
    if (dpT[rt][s] + 1 < bestBlocks) { bestBlocks = dpT[rt][s] + 1; bestS = s; }
  }
  assert(bestS >= 1);
  assert(bestBlocks <= 1447);            // 20 位三角域：c(c+1)/2 <= 2^20

  // ---------- 还原决策：curSz / merged（父先于子） ----------
  curSz.assign(n, 0);
  merged.assign(n, std::vector<char>());
  for (int v = 0; v < n; v++) merged[v].assign(kids[v].size(), 0);
  curSz[rt] = bestS;
  for (int oi = 0; oi < n; oi++) {
    int v = orderV[oi];
    int kc = (int)kids[v].size();
    std::vector<std::vector<int> > pref(kc + 1, std::vector<int>(M + 1, INF));
    pref[0][1] = 0;
    for (int k = 0; k < kc; k++) {
      int c = kids[v][k];
      int bestC = INF;
      for (int t = 1; t <= M; t++) bestC = std::min(bestC, dpT[c][t]);
      for (int s = 1; s <= M; s++) {
        if (pref[k][s] >= INF) continue;
        if (bestC < INF) pref[k + 1][s] = std::min(pref[k + 1][s], pref[k][s] + bestC + 1);
        for (int t = 1; s + t <= M; t++)
          if (dpT[c][t] < INF) pref[k + 1][s + t] = std::min(pref[k + 1][s + t], pref[k][s] + dpT[c][t]);
      }
    }
    int s = curSz[v];
    assert(s >= 1 && s <= M);
    assert(pref[kc][s] == dpT[v][s]);
    for (int k = kc - 1; k >= 0; k--) {
      int c = kids[v][k];
      bool done = false;
      for (int t = 1; t + 1 <= s && t <= M; t++) {
        if (dpT[c][t] >= INF || pref[k][s - t] >= INF) continue;
        if (pref[k][s - t] + dpT[c][t] == pref[k + 1][s]) {
          merged[v][k] = 1;
          curSz[c] = t;
          s -= t;
          done = true;
          break;
        }
      }
      if (done) continue;
      int bt = -1, bv = INF;
      for (int t = 1; t <= M; t++)
        if (dpT[c][t] < bv) { bv = dpT[c][t]; bt = t; }
      assert(bt >= 1 && pref[k][s] < INF);
      assert(pref[k][s] + bv + 1 == pref[k + 1][s]);
      merged[v][k] = 0;
      curSz[c] = bt;
    }
    assert(s == 1);
  }

  // ---------- 落块（子先于父）+ 块树 ----------
  std::vector<std::vector<int> > openList(n), blocks;
  std::vector<int> topOfBlock, parVertexOfTop;
  for (int oi = n - 1; oi >= 0; oi--) {
    int v = orderV[oi];
    std::vector<int> lst;
    lst.push_back(v);
    for (int k = 0; k < (int)kids[v].size(); k++) {
      int c = kids[v][k];
      if (merged[v][k]) {
        for (size_t i = 0; i < openList[c].size(); i++) lst.push_back(openList[c][i]);
      } else {
        blocks.push_back(openList[c]);
        topOfBlock.push_back(c);
        parVertexOfTop.push_back(v);
      }
    }
    openList[v].swap(lst);
  }
  blocks.push_back(openList[rt]);
  topOfBlock.push_back(rt);
  parVertexOfTop.push_back(-1);
  const int c0 = (int)blocks.size();
  assert(c0 == bestBlocks);

  blkIndex.assign(n, -1);
  for (int bid = 0; bid < c0; bid++) {
    assert(!blocks[bid].empty() && (int)blocks[bid].size() <= M);
    for (size_t i = 0; i < blocks[bid].size(); i++) {
      assert(blkIndex[blocks[bid][i]] < 0);
      blkIndex[blocks[bid][i]] = bid;
    }
  }

  int rootBlk = -1;
  std::vector<std::vector<int> > blkKids(c0);
  std::vector<int> blkPar(c0, -1);
  for (int bid = 0; bid < c0; bid++) {
    if (parVertexOfTop[bid] < 0) { assert(rootBlk < 0); rootBlk = bid; continue; }
    int pb = blkIndex[parVertexOfTop[bid]];
    assert(pb >= 0 && pb != bid);
    blkPar[bid] = pb;
    blkKids[pb].push_back(bid);
  }
  assert(rootBlk >= 0);

  // BFS 编号 ⇒ 祖先块编号一定小于后代块（情形 3 的判定用 a < b）
  std::vector<int> newId(c0, -1), q;
  q.push_back(rootBlk);
  newId[rootBlk] = 0;
  for (size_t qi = 0; qi < q.size(); qi++) {
    int v = q[qi];
    for (size_t i = 0; i < blkKids[v].size(); i++) {
      int u = blkKids[v][i];
      newId[u] = (int)q.size();
      q.push_back(u);
    }
  }
  assert((int)q.size() == c0);
  numBlocks = c0;
  topOf.assign(c0, -1);
  parBlk.assign(c0, -1);
  shapeOf.assign(c0, -1);
  for (int bid = 0; bid < c0; bid++) {
    topOf[newId[bid]] = topOfBlock[bid];
    if (blkPar[bid] >= 0) parBlk[newId[bid]] = newId[blkPar[bid]];
  }

  // ---------- 规范先序编号 + 形态 ----------
  // 注意：必须先把全树的临时块号整体换成 BFS 编号，再做形态/编号计算。
  // （若边算边换，未处理的块会与新编号撞值 ⇒ canonStr 会把两块当同一块，块内出现 >8 顶点）
  std::vector<int> invBid(c0, -1);
  for (int t = 0; t < c0; t++) invBid[newId[t]] = t;
  for (int v = 0; v < n; v++) blkIndex[v] = newId[blkIndex[v]];
  rankOf.assign(n, -1);
  for (int bid = 0; bid < c0; bid++) {
    int t = topOf[bid];
    int cnt = 0;
    assert((int)blocks[invBid[bid]].size() <= M);
    shapeOf[bid] = shapeIndex(canonStr(t, -1));
    assignRanks(t, -1, cnt);
    assert(cnt == (int)blocks[invBid[bid]].size());
  }

  for (int v = 0; v < n; v++) {
    int id = M * blkIndex[v] + rankOf[v];
    assert(rankOf[v] >= 0);
    assert(0 <= id && id <= 2 * n + 19);
    SetID(v, id);
  }
}

std::string SendA(std::string S) {
  using namespace ali_solver;
  int idx = 0;
  for (size_t i = 0; i < S.size(); i++) idx = idx * 2 + (S[i] - '0');
  // 三角解码：idx = b(b+1)/2 + a, a <= b
  int b = 0;
  while ((long long)(b + 1) * (b + 2) / 2 <= idx) b++;
  int a = idx - b * (b + 1) / 2;
  assert(0 <= a && a <= b);
  assert(b < numBlocks);

  long long code;
  if (a == b) {
    code = shapeOf[a];
  } else {
    // 判断块 a 是不是块 b 的祖先块（BFS 编号 ⇒ 祖先编号更小）
    int x = b;
    while (x >= 0 && x != a) x = parBlk[x];
    if (x == a) {
      int cur = b;
      while (parBlk[cur] != a) cur = parBlk[cur];
      assert(cur >= 0);
      // 出口顶点 w = 块 cur 的顶点的父亲，必落在块 a 内
      int topv = topOf[cur];
      int w = par[topv];
      assert(w >= 0 && blkIndex[w] == a);
      int wr = rankOf[w];
      assert(0 <= wr && wr < M);
      int d2 = dep[topOf[b]] - dep[w];              // dist(w, rB)，>= 1（rB 是 b 的块的顶）
      assert(0 <= d2 && d2 < QC);
      code = BASE3 + ((long long)(shapeOf[a] * M + wr) * 93 + shapeOf[b]) * QC + d2;
    } else {
      long long D = distVertex(topOf[a], topOf[b]);
      assert(0 <= D && D < QC);
      code = BASE2 + ((long long)shapeOf[a] * 93 + shapeOf[b]) * QC + D;
    }
  }
  assert(0 <= code && code < CODEMAX);
  return encodeVar((unsigned long long)code + 1ULL);
}
//===END Ali.cpp===

//===BEGIN Benjamin.cpp===
#include "Benjamin.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>

namespace ben_solver {

const int M = 8;
const int QC = 10000;
const long long BASE2 = 93LL;
const long long BASE3 = 93LL + 93LL * 93LL * QC;

int n, X, Y;
std::string T;

// ---------- 与 Ali 完全同一套 93 形态表 ----------
std::vector<std::string> genOfSize(int m) {
  std::vector<std::string> res;
  if (m <= 0) return res;
  if (m == 1) { res.push_back("()"); return res; }
  {
    std::vector<std::string> a = genOfSize(m - 1);
    for (size_t i = 0; i < a.size(); i++) res.push_back("(" + a[i] + ")");
  }
  for (int i = 1; 2 * i <= m - 1; i++) {
    int j = m - 1 - i;
    std::vector<std::string> A = genOfSize(i), B = genOfSize(j);
    for (size_t x = 0; x < A.size(); x++)
      for (size_t y = 0; y < B.size(); y++) {
        if (i == j && A[x] > B[y]) continue;
        std::string s1 = A[x], s2 = B[y];
        if (s2 < s1) std::swap(s1, s2);
        res.push_back("(" + s1 + s2 + ")");
      }
  }
  return res;
}

const std::vector<std::string>& shapeTable() {
  static std::vector<std::string> tbl;
  if (tbl.empty()) {
    for (int m = 1; m <= M; m++) {
      std::vector<std::string> v = genOfSize(m);
      tbl.insert(tbl.end(), v.begin(), v.end());
    }
    std::sort(tbl.begin(), tbl.end());
    tbl.erase(std::unique(tbl.begin(), tbl.end()), tbl.end());
  }
  return tbl;
}

void parseShape(const std::string& s, std::vector<int>& p) {
  p.clear();
  std::vector<int> st;
  for (size_t i = 0; i < s.size(); i++) {
    if (s[i] == '(') {
      int id = (int)p.size();
      p.push_back(st.empty() ? -1 : st.back());
      st.push_back(id);
    } else {
      assert(!st.empty());
      st.pop_back();
    }
  }
  assert(st.empty());
}

struct ShapeInfo {
  int sz;
  int dp[8];          // 块内深度（到块根距离）
  int ds[8][8];       // 块内点对距离
};

const std::vector<ShapeInfo>& shapeInfo() {
  static std::vector<ShapeInfo> t;
  if (t.empty()) {
    const std::vector<std::string>& tbl = shapeTable();
    assert(tbl.size() == 93);
    t.resize(tbl.size());
    for (size_t i = 0; i < tbl.size(); i++) {
      std::vector<int> p;
      parseShape(tbl[i], p);
      ShapeInfo& s = t[i];
      s.sz = (int)p.size();
      assert(s.sz >= 1 && s.sz <= M);
      for (int k = 0; k < 8; k++) {
        s.dp[k] = 0;
        for (int j = 0; j < 8; j++) s.ds[k][j] = 0;
      }
      for (int k = 0; k < s.sz; k++) s.dp[k] = (p[k] < 0) ? 0 : s.dp[p[k]] + 1;
      for (int u = 0; u < s.sz; u++)
        for (int v = 0; v < s.sz; v++) {
          int uu = u, vv = v;
          while (s.dp[uu] > s.dp[vv]) uu = p[uu];
          while (s.dp[vv] > s.dp[uu]) vv = p[vv];
          while (uu != vv) { uu = p[uu]; vv = p[vv]; }
          s.ds[u][v] = s.dp[u] + s.dp[v] - 2 * s.dp[uu];
        }
    }
  }
  return t;
}

int getBit(int pos) {
  assert(0 <= pos && pos < (int)T.size());
  return T[pos] - '0';
}

// 变长解码：长度 k 的串 ⇒ 值 (2^k - 1) + code
unsigned long long decodeVar() {
  int len = (int)T.size();
  assert(len >= 1 && len <= 40);
  unsigned long long code = 0;
  for (int i = 0; i < len; i++) code = code * 2ULL + (unsigned long long)getBit(i);
  return ((1ULL << len) - 1ULL) + code;
}

}  // namespace ben_solver

std::string SendB(int N, int X, int Y) {
  using namespace ben_solver;
  n = N;
  ::ben_solver::X = X;
  ::ben_solver::Y = Y;
  assert(2 <= n);
  int a = X / M, b = Y / M;
  if (a > b) std::swap(a, b);
  long long idx = (long long)b * (b + 1) / 2 + a;
  assert(idx < (1LL << 20));
  std::string s(20, '0');
  for (int i = 19; i >= 0; i--) { s[i] = char('0' + (int)(idx & 1)); idx >>= 1; }
  return s;
}

int Answer(std::string TT) {
  using namespace ben_solver;
  T = TT;
  int blkX = X / M, rankX = X % M;
  int blkY = Y / M, rankY = Y % M;
  int a = blkX, b = blkY, ra = rankX, rb = rankY;
  if (a > b) { std::swap(a, b); std::swap(ra, rb); }
  (void)a;
  (void)b;

  unsigned long long v = decodeVar();
  long long code = (long long)(v - 1ULL);
  const std::vector<ShapeInfo>& si = shapeInfo();

  if (code < BASE2) {
    int sh = (int)code;
    assert(sh < (int)si.size());
    assert(ra < si[sh].sz && rb < si[sh].sz);
    return si[sh].ds[ra][rb];
  }
  if (code < BASE3) {
    long long x = code - BASE2;
    int D = (int)(x % QC); x /= QC;
    int shB = (int)(x % 93); x /= 93;
    int shA = (int)x;
    assert(shA < (int)si.size() && shB < (int)si.size());
    assert(ra < si[shA].sz && rb < si[shB].sz);
    return si[shA].dp[ra] + D + si[shB].dp[rb];
  }
  long long x = code - BASE3;
  int d2 = (int)(x % QC); x /= QC;
  int shB = (int)(x % 93); x /= 93;
  int t = (int)x;
  int wr = t % M, shA = t / M;
  assert(shA < (int)si.size() && shB < (int)si.size());
  assert(ra < si[shA].sz && wr < si[shA].sz && rb < si[shB].sz);
  return si[shA].ds[ra][wr] + d2 + si[shB].dp[rb];
}
//===END Benjamin.cpp===
