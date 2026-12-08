// UOJ #760 / IOI2022 "Digital Circuit" -- function style (init / count_ways).
//
// Model (derived before coding):
//   c_v = #inputs (children) of threshold gate v.
//   C_v = #parameter assignments inside subtree(v) = prod_{u in sub(v)} c_u.
//   f_v(0) = #assignments of subtree(v) making v output 0.
//   A gate with c inputs and k of them 1 outputs 0 for exactly (c-k) parameter
//   values, so
//      f_v(0) = sum_{S subset children} (prod_{u in S} f_u(1) prod_{u not in S} f_u(0)) (c-|S|)
//             = sum_{u child} f_u(0) * prod_{w child, w != u} C_w .
//   Unrolling to the leaves:  f_0(0) = sum_j f_j(0) * K_j, where
//      K_j = prod_{v threshold : v is NOT an ancestor of j} c_v ,
//   hence answer = C_0 - f_0(0) = sum_j A_j * K_j  (mod MOD).
//   K_j is a pure product of off-path c's => no modular inverse is used.
//   That matters: MOD = 1000002022 = 2 * 223 * 2242157, and c_v = 2 already
//   makes inv(c_v) nonexistent for any binary gate (subtasks 2,4,5,6,7).
//   Every query is a range xor of A, so a lazy segment tree over
//   s_j = (1-A_j)*K_j gives O(log M) per query.
#include "circuit.h"

#include <cassert>
#include <vector>

namespace {

const int MOD = 1000002022;

int NG, NI;              // #gates, #input gates
int LEAF;                // segment-tree leaf count (power of two)
std::vector<int> sum0;   // mutable: sum of (1-A_j)*K_j in node
std::vector<int> totK;   // static : sum of K_j in node
std::vector<char> lz;    // pending range-xor
std::vector<int> K;      // K_j, j = 0..M-1 (gate N+j)
std::vector<int> initA;  // initial input-gate states

inline void flipNode(int x) {
  int v = totK[x] - sum0[x];
  if (v < 0) v += MOD;
  sum0[x] = v;
  lz[x] ^= 1;
}

inline void push(int x) {
  if (lz[x]) {
    flipNode(x << 1);
    flipNode(x << 1 | 1);
    lz[x] = 0;
  }
}

void build(int x, int l, int r) {
  lz[x] = 0;
  if (r - l == 1) {
    totK[x] = (l < NI) ? K[l] : 0;
    sum0[x] = (l < NI && initA[l]) ? 0 : totK[x];
    return;
  }
  int m = (l + r) >> 1;
  build(x << 1, l, m);
  build(x << 1 | 1, m, r);
  totK[x] = (int)((totK[x << 1] + (long long)totK[x << 1 | 1]) % MOD);
  sum0[x] = (int)((sum0[x << 1] + (long long)sum0[x << 1 | 1]) % MOD);
}

void upd(int x, int l, int r, int ql, int qr) {
  if (qr <= l || r <= ql) return;
  if (ql <= l && r <= qr) { flipNode(x); return; }
  push(x);
  int m = (l + r) >> 1;
  upd(x << 1, l, m, ql, qr);
  upd(x << 1 | 1, m, r, ql, qr);
  int s = sum0[x << 1] + sum0[x << 1 | 1];
  if (s >= MOD) s -= MOD;
  sum0[x] = s;
}

int C0;                  // C_0 = prod of every c_v

}  // namespace

void init(int N, int M, std::vector<int> P, std::vector<int> A) {
  NG = N + M;
  NI = M;
  assert((int)P.size() == NG);
  assert((int)A.size() == M);
  assert(P[0] == -1);
  for (int i = 1; i < NG; ++i) assert(0 <= P[i] && P[i] < i && P[i] <= N - 1);

  std::vector<std::vector<int> > ch(N);
  for (int i = 1; i < NG; ++i) ch[P[i]].push_back(i);
  for (int v = 0; v < N; ++v) assert(!ch[v].empty());

  // R[v] = C_v (bottom-up; parents have smaller index).
  std::vector<int> R(NG, 1);
  for (int v = NG - 1; v >= 1; --v) {
    if (v < N) R[v] = (int)(R[v] * (long long)ch[v].size() % MOD);
    int p = P[v];
    R[p] = (int)(R[p] * (long long)R[v] % MOD);
  }
  R[0] = (int)(R[0] * (long long)ch[0].size() % MOD);
  C0 = R[0];

  // E[v] = product of R over off-path child-subtrees on the root->v path.
  std::vector<int> E(NG, 1), pref;
  for (int v = 0; v < N; ++v) {
    int d = (int)ch[v].size();
    pref.assign(d + 1, 1);
    for (int i = 0; i < d; ++i)
      pref[i + 1] = (int)(pref[i] * (long long)R[ch[v][i]] % MOD);
    int suf = 1;
    for (int i = d - 1; i >= 0; --i) {
      int u = ch[v][i];
      E[u] = (int)(E[v] * (long long)pref[i] % MOD * suf % MOD);
      suf = (int)(suf * (long long)R[u] % MOD);
    }
  }

  K.resize(M);
  for (int j = 0; j < M; ++j) K[j] = E[N + j];
  initA = A;

  LEAF = 1;
  while (LEAF < M) LEAF <<= 1;
  int sz = LEAF << 1;
  sum0.assign(sz, 0);
  totK.assign(sz, 0);
  lz.assign(sz, 0);
  build(1, 0, LEAF);
}

int count_ways(int L, int R) {
  int ql = L - NG + NI;   // L - N
  int qr = R - NG + NI;   // R - N (inclusive)
  assert(0 <= ql && ql <= qr && qr < NI);
  upd(1, 0, LEAF, ql, qr + 1);
  int ans = C0 - sum0[1];
  if (ans < 0) ans += MOD;
  return ans;
}
