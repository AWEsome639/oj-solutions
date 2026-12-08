// UOJ #726 【JOISC2022】飞机旅行 (Flights) —— 通信题，G 版（uoj-726g）
// 本文件把 Ali.cpp 与 Benjamin.cpp 合在一起方便本地自测；
// 两段标记之间的内容切开即得两份提交文件（互不共享全局变量，可安全分开）。
//
// G 版 = F 版（M = 8 树分块，c ≤ 1425 ≤ 1447，L = 29）之上，换掉「编号规则」并
// 把码域从「形态索引」换成「距离维」的等价类索引（第 7 轮）。
//
// 【第 7 轮要修的对齐缺陷】上一轮实验版（build726f/96 分档）用
//      rank = 按 (块内深度, K(v)) 排序  ，K(v) = 以 v 为标记位的「子树」规范串
// 而 ShapeInfo 用的是 K(v) = 以 v 为标记位的「整块」规范串。两者在同深度结点上
// 顺序不同 ⇒ Ali 的 rank 与 ShapeInfo 的位置错位 ⇒ 42,640 例里 4,486 例 BAD。
// 本轮改成两侧都只能复现的规则：
//      rank = 按 (块内深度, 规范先序下标) 升序
// 规范先序下标 = 孩子按规范串排序后先序 DFS 的下标（与 shapeTable 串解码同序）。
// 完全相同的兄弟子树互换只是块的自同构，冻结所有点对距离 ⇒ 对齐是「任意同构代表」
// 意义下唯一，故两侧必然一致（可证，不再靠巧合）。
//
// 【码域】三情形仍取「和」不是 max（Ali 的信必须与树无关）：
//   情形 1（同块 a = b）           : shape(a) ∈ [0,93)
//   情形 2（块树上互不祖先）        : DV(a) × DV(b) × D = dist(rA,rB) ≤ 9999
//   情形 3（a 是 b 的祖先块）       : MV(a→w) × DV(b) × D' = dist(w,rB) ≤ 9999
// DV = 块内深度剖面（rank 单调 ⇒ 排序后去重），MV = 到出口 w 的距离剖面。
// 总数 = 93 + |DV|²·10⁴ + |MV|·|DV|·10⁴。

//===BEGIN Ali.cpp===
#include "Ali.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>

namespace ali_solver {

const int M = 8;
const int QC = 10000;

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

int shapeIndex(const std::string& s) {
  const std::vector<std::string>& t = shapeTable();
  assert(t.size() == 93);
  int i = (int)(std::lower_bound(t.begin(), t.end(), s) - t.begin());
  assert(i < (int)t.size());
  assert(t[i] == s);
  return i;
}

// ---------- 标记规范串 K(v)：把 v 的括号换成 {} ⇒ 每个顶点得到不同的串 ----------
std::string kvRec(const std::vector<std::vector<int> >& ch, int v, int mark) {
  std::vector<std::string> ks;
  for (size_t i = 0; i < ch[v].size(); i++) ks.push_back(kvRec(ch, ch[v][i], mark));
  std::sort(ks.begin(), ks.end());
  bool mk = (v == mark);
  std::string s = mk ? "{" : "(";
  for (size_t i = 0; i < ks.size(); i++) s += ks[i];
  s += mk ? "}" : ")";
  return s;
}

std::string kvBlock(int v, int p, int mark) {
  std::vector<std::string> ks;
  for (size_t i = 0; i < g[v].size(); i++) {
    int u = g[v][i];
    if (u == p || blkIndex[u] != blkIndex[v]) continue;
    ks.push_back(kvBlock(u, v, mark));
  }
  std::sort(ks.begin(), ks.end());
  bool mk = (v == mark);
  std::string s = mk ? "{" : "(";
  for (size_t i = 0; i < ks.size(); i++) s += ks[i];
  s += mk ? "}" : ")";
  return s;
}

// ---------- 形态表：按 (深度, K(v)) 重排成「按深度编号」，块内深度 = 排序键 ----------
struct ShapeInfo {
  int sz;
  int dp[8];
  int ds[8][8];
};

const std::vector<ShapeInfo>& shapeInfo() {
  static std::vector<ShapeInfo> t;
  if (t.empty()) {
    const std::vector<std::string>& tbl = shapeTable();
    assert(tbl.size() == 93);
    t.resize(tbl.size());
    for (size_t i = 0; i < tbl.size(); i++) {
      const std::string& s = tbl[i];
      std::vector<int> p;
      std::vector<int> st;
      for (size_t k = 0; k < s.size(); k++) {
        if (s[k] == '(') {
          int id = (int)p.size();
          p.push_back(st.empty() ? -1 : st.back());
          st.push_back(id);
        } else {
          assert(!st.empty());
          st.pop_back();
        }
      }
      assert(st.empty());
      int sz = (int)p.size();
      std::vector<std::vector<int> > ch(sz);
      for (int k = 0; k < sz; k++)
        if (p[k] >= 0) ch[p[k]].push_back(k);
      int d[8];
      for (int k = 0; k < sz; k++) d[k] = (p[k] < 0) ? 0 : d[p[k]] + 1;
      std::vector<int> ord(sz);
      for (int k = 0; k < sz; k++) ord[k] = k;
      // 编号规则：块内按 (深度, 规范先序下标) 升序 —— 树侧完全可复现，
      // 因此 rank 既是「深度单调」的，又与 ShapeInfo 的结点编号逐位对齐。
      std::sort(ord.begin(), ord.end(), [&](int A, int B) {
        if (d[A] != d[B]) return d[A] < d[B];
        return A < B;
      });
      std::vector<int> npos(sz);
      for (int k = 0; k < sz; k++) npos[ord[k]] = k;
      std::vector<int> np(sz, -1);
      for (int k = 0; k < sz; k++)
        if (p[k] >= 0) np[npos[k]] = npos[p[k]];
      ShapeInfo& si = t[i];
      si.sz = sz;
      for (int k = 0; k < 8; k++) {
        si.dp[k] = 0;
        for (int j = 0; j < 8; j++) si.ds[k][j] = 0;
      }
      for (int k = 0; k < sz; k++) si.dp[k] = (np[k] < 0) ? 0 : si.dp[np[k]] + 1;
      for (int u = 0; u < sz; u++)
        for (int v = 0; v < sz; v++) {
          int uu = u, vv = v;
          while (si.dp[uu] > si.dp[vv]) uu = np[uu];
          while (si.dp[vv] > si.dp[uu]) vv = np[vv];
          while (uu != vv) { uu = np[uu]; vv = np[vv]; }
          si.ds[u][v] = si.dp[u] + si.dp[v] - 2 * si.dp[uu];
        }
    }
  }
  return t;
}

// ---------- 等价类表：情形 2 用「深度剖面」，情形 3 用「到出口的距离向量」 ----------
const std::vector<std::vector<int> >& dvPool() {
  static std::vector<std::vector<int> > pool;
  if (pool.empty()) {
    const std::vector<ShapeInfo>& si = shapeInfo();
    for (size_t i = 0; i < si.size(); i++) {
      std::vector<int> v;
      for (int k = 0; k < si[i].sz; k++) v.push_back(si[i].dp[k]);
      pool.push_back(v);
    }
    std::sort(pool.begin(), pool.end());
    pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
  }
  return pool;
}

const std::vector<std::vector<int> >& mvPool() {
  static std::vector<std::vector<int> > pool;
  if (pool.empty()) {
    const std::vector<ShapeInfo>& si = shapeInfo();
    for (size_t i = 0; i < si.size(); i++)
      for (int w = 0; w < si[i].sz; w++) {
        std::vector<int> v;
        for (int k = 0; k < si[i].sz; k++) v.push_back(si[i].ds[k][w]);
        pool.push_back(v);
      }
    std::sort(pool.begin(), pool.end());
    pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
  }
  return pool;
}

int dvOfShape(int sh) {
  const std::vector<ShapeInfo>& si = shapeInfo();
  std::vector<int> v;
  for (int k = 0; k < si[sh].sz; k++) v.push_back(si[sh].dp[k]);
  const std::vector<std::vector<int> >& pool = dvPool();
  int i = (int)(std::lower_bound(pool.begin(), pool.end(), v) - pool.begin());
  assert(i < (int)pool.size() && pool[i] == v);
  return i;
}

int mvOf(int sh, int w) {
  const std::vector<ShapeInfo>& si = shapeInfo();
  assert(0 <= w && w < si[sh].sz);
  std::vector<int> v;
  for (int k = 0; k < si[sh].sz; k++) v.push_back(si[sh].ds[k][w]);
  const std::vector<std::vector<int> >& pool = mvPool();
  int i = (int)(std::lower_bound(pool.begin(), pool.end(), v) - pool.begin());
  assert(i < (int)pool.size() && pool[i] == v);
  return i;
}

// ---------- 块内规范串（只判形态，与编号无关） ----------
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

// 块的规范先序下标：孩子按规范串排序后先序 DFS（与 shapeTable 的串解码顺序一致）
void canonPreorder(int v, int p, int& cnt, std::vector<int>& preIdx) {
  preIdx[v] = cnt++;
  std::vector<std::pair<std::string, int> > ch;
  for (size_t i = 0; i < g[v].size(); i++) {
    int u = g[v][i];
    if (u == p || blkIndex[u] != blkIndex[v]) continue;
    ch.push_back(std::make_pair(canonStr(u, v), u));
  }
  std::sort(ch.begin(), ch.end());
  for (size_t i = 0; i < ch.size(); i++) canonPreorder(ch[i].second, v, cnt, preIdx);
}

// 编号规则：按 (块内深度, 规范先序下标) 升序。两侧都只能从这个规则复现，
// 因此 rank ↔ ShapeInfo 位置严格一一对应，且 rank 单调不减于深度（⇒ dv 是排好序的）。
void assignRanks(int top) {
  std::vector<int> vs;
  std::vector<int> stk;
  stk.push_back(top);
  while (!stk.empty()) {
    int v = stk.back();
    stk.pop_back();
    vs.push_back(v);
    for (size_t i = 0; i < g[v].size(); i++) {
      int u = g[v][i];
      if (u == par[v] || blkIndex[u] != blkIndex[v]) continue;
      stk.push_back(u);
    }
  }
  std::vector<int> preIdx(n, -1);
  int cnt = 0;
  canonPreorder(top, -1, cnt, preIdx);
  std::vector<std::pair<std::pair<int, int>, int> > key;
  for (size_t i = 0; i < vs.size(); i++) {
    int v = vs[i];
    assert(preIdx[v] >= 0);
    key.push_back(std::make_pair(std::make_pair(dep[v] - dep[top], preIdx[v]), v));
  }
  std::sort(key.begin(), key.end());
  for (size_t i = 0; i < key.size(); i++) rankOf[key[i].second] = (int)i;
  assert((int)key.size() == (int)vs.size());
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

  par.assign(n, -1);
  dep.assign(n, 0);
  kids.assign(n, std::vector<int>());
  orderV.clear();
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
        if (bestC < INF) nxt[s] = std::min(nxt[s], cur[s] + bestC + 1);
        for (int t = 1; s + t <= M; t++)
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
  assert(bestBlocks <= 1447);

  // ---------- 还原决策 ----------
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

  // ---------- 落块 + 块树 ----------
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

  std::vector<int> invBid(c0, -1);
  for (int t = 0; t < c0; t++) invBid[newId[t]] = t;
  for (int v = 0; v < n; v++) blkIndex[v] = newId[blkIndex[v]];
  rankOf.assign(n, -1);
  for (int bid = 0; bid < c0; bid++) {
    int t = topOf[bid];
    assert((int)blocks[invBid[bid]].size() <= M);
    shapeOf[bid] = shapeIndex(canonStr(t, -1));
    assignRanks(t);
    int cnt = 0;
    for (size_t i = 0; i < blocks[invBid[bid]].size(); i++)
      if (rankOf[blocks[invBid[bid]][i]] >= 0) cnt++;
    assert(cnt == (int)blocks[invBid[bid]].size());
  }

  // 码域自检
  {
    long long N2 = (long long)dvPool().size();
    long long N3 = (long long)mvPool().size();
    long long cm = 93 + N2 * N2 * QC + N3 * N2 * QC;
    assert(cm <= (1LL << 29) - 2);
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
  int b = 0;
  while ((long long)(b + 1) * (b + 2) / 2 <= idx) b++;
  int a = idx - b * (b + 1) / 2;
  assert(0 <= a && a <= b);
  assert(b < numBlocks);

  const long long N2 = (long long)dvPool().size();
  const long long N3 = (long long)mvPool().size();
  const long long BASE2 = 93LL;
  const long long BASE3 = BASE2 + N2 * N2 * QC;
  const long long CODEMAX = BASE3 + N3 * N2 * QC;

  long long code;
  if (a == b) {
    code = shapeOf[a];
  } else {
    int x = b;
    while (x >= 0 && x != a) x = parBlk[x];
    if (x == a) {
      int cur = b;
      while (parBlk[cur] != a) cur = parBlk[cur];
      assert(cur >= 0);
      int topv = topOf[cur];
      int w = par[topv];
      assert(w >= 0 && blkIndex[w] == a);
      int wr = rankOf[w];
      assert(0 <= wr && wr < M);
      int d2 = dep[topOf[b]] - dep[w];
      assert(0 <= d2 && d2 < QC);
      int mva = mvOf(shapeOf[a], wr);
      int dvb = dvOfShape(shapeOf[b]);
      code = BASE3 + ((long long)mva * N2 + dvb) * QC + d2;
    } else {
      long long D = distVertex(topOf[a], topOf[b]);
      assert(0 <= D && D < QC);
      long long dva = dvOfShape(shapeOf[a]);
      long long dvb = dvOfShape(shapeOf[b]);
      code = BASE2 + (dva * N2 + dvb) * QC + D;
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

int n, X, Y;
std::string T;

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

std::string kvRec(const std::vector<std::vector<int> >& ch, int v, int mark) {
  std::vector<std::string> ks;
  for (size_t i = 0; i < ch[v].size(); i++) ks.push_back(kvRec(ch, ch[v][i], mark));
  std::sort(ks.begin(), ks.end());
  bool mk = (v == mark);
  std::string s = mk ? "{" : "(";
  for (size_t i = 0; i < ks.size(); i++) s += ks[i];
  s += mk ? "}" : ")";
  return s;
}

struct ShapeInfo {
  int sz;
  int dp[8];
  int ds[8][8];
};

const std::vector<ShapeInfo>& shapeInfo() {
  static std::vector<ShapeInfo> t;
  if (t.empty()) {
    const std::vector<std::string>& tbl = shapeTable();
    assert(tbl.size() == 93);
    t.resize(tbl.size());
    for (size_t i = 0; i < tbl.size(); i++) {
      const std::string& s = tbl[i];
      std::vector<int> p;
      std::vector<int> st;
      for (size_t k = 0; k < s.size(); k++) {
        if (s[k] == '(') {
          int id = (int)p.size();
          p.push_back(st.empty() ? -1 : st.back());
          st.push_back(id);
        } else {
          assert(!st.empty());
          st.pop_back();
        }
      }
      assert(st.empty());
      int sz = (int)p.size();
      std::vector<std::vector<int> > ch(sz);
      for (int k = 0; k < sz; k++)
        if (p[k] >= 0) ch[p[k]].push_back(k);
      int d[8];
      for (int k = 0; k < sz; k++) d[k] = (p[k] < 0) ? 0 : d[p[k]] + 1;
      std::vector<int> ord(sz);
      for (int k = 0; k < sz; k++) ord[k] = k;
      // 编号规则：块内按 (深度, 规范先序下标) 升序 —— 树侧完全可复现，
      // 因此 rank 既是「深度单调」的，又与 ShapeInfo 的结点编号逐位对齐。
      std::sort(ord.begin(), ord.end(), [&](int A, int B) {
        if (d[A] != d[B]) return d[A] < d[B];
        return A < B;
      });
      std::vector<int> npos(sz);
      for (int k = 0; k < sz; k++) npos[ord[k]] = k;
      std::vector<int> np(sz, -1);
      for (int k = 0; k < sz; k++)
        if (p[k] >= 0) np[npos[k]] = npos[p[k]];
      ShapeInfo& si = t[i];
      si.sz = sz;
      for (int k = 0; k < 8; k++) {
        si.dp[k] = 0;
        for (int j = 0; j < 8; j++) si.ds[k][j] = 0;
      }
      for (int k = 0; k < sz; k++) si.dp[k] = (np[k] < 0) ? 0 : si.dp[np[k]] + 1;
      for (int u = 0; u < sz; u++)
        for (int v = 0; v < sz; v++) {
          int uu = u, vv = v;
          while (si.dp[uu] > si.dp[vv]) uu = np[uu];
          while (si.dp[vv] > si.dp[uu]) vv = np[vv];
          while (uu != vv) { uu = np[uu]; vv = np[vv]; }
          si.ds[u][v] = si.dp[u] + si.dp[v] - 2 * si.dp[uu];
        }
    }
  }
  return t;
}

const std::vector<std::vector<int> >& dvPool() {
  static std::vector<std::vector<int> > pool;
  if (pool.empty()) {
    const std::vector<ShapeInfo>& si = shapeInfo();
    for (size_t i = 0; i < si.size(); i++) {
      std::vector<int> v;
      for (int k = 0; k < si[i].sz; k++) v.push_back(si[i].dp[k]);
      pool.push_back(v);
    }
    std::sort(pool.begin(), pool.end());
    pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
  }
  return pool;
}

const std::vector<std::vector<int> >& mvPool() {
  static std::vector<std::vector<int> > pool;
  if (pool.empty()) {
    const std::vector<ShapeInfo>& si = shapeInfo();
    for (size_t i = 0; i < si.size(); i++)
      for (int w = 0; w < si[i].sz; w++) {
        std::vector<int> v;
        for (int k = 0; k < si[i].sz; k++) v.push_back(si[i].ds[k][w]);
        pool.push_back(v);
      }
    std::sort(pool.begin(), pool.end());
    pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
  }
  return pool;
}

int getBit(int pos) {
  assert(0 <= pos && pos < (int)T.size());
  return T[pos] - '0';
}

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
  const std::vector<std::vector<int> >& dvp = dvPool();
  const std::vector<std::vector<int> >& mvp = mvPool();
  const long long N2 = (long long)dvp.size();
  const long long N3 = (long long)mvp.size();
  const long long BASE2 = 93LL;
  const long long BASE3 = BASE2 + N2 * N2 * QC;

  if (code < BASE2) {
    int sh = (int)code;
    assert(sh < (int)si.size());
    assert(ra < si[sh].sz && rb < si[sh].sz);
    return si[sh].ds[ra][rb];
  }
  if (code < BASE3) {
    long long x = code - BASE2;
    int D = (int)(x % QC); x /= QC;
    int dvb = (int)(x % N2); x /= N2;
    int dva = (int)x;
    assert(dva < (int)N2 && dvb < (int)N2);
    assert(ra < (int)dvp[dva].size() && rb < (int)dvp[dvb].size());
    return dvp[dva][ra] + D + dvp[dvb][rb];
  }
  assert(code < BASE3 + N3 * N2 * QC);
  long long x = code - BASE3;
  int d2 = (int)(x % QC); x /= QC;
  int dvb = (int)(x % N2); x /= N2;
  int mva = (int)x;
  assert(mva < (int)N3 && dvb < (int)N2);
  assert(ra < (int)mvp[mva].size() && rb < (int)dvp[dvb].size());
  return mvp[mva][ra] + d2 + dvp[dvb][rb];
}
//===END Benjamin.cpp===
