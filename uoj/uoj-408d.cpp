// UOJ #408 【IOI2018】机械娃娃 (doll) -- function style, NO main.  4th version.
//
// The whole circuit is ONE router (see uoj-408d.md):
//   * C[x] = E for every x in 0..M, where E is the single router's entry switch.
//   * E is entered exactly N+1 times per period and emits, in order,
//         A[0], A[1], ..., A[N-1], 0        (the last 0 = "back to the start").
//   The walk is then: 0 -> E -> emit A[0] -> C[A[0]] = E -> emit A[1] -> ...
//                     -> emit A[N-1] -> E -> 0,  and it stops with every switch at X.
//   Nothing forces the M+1 continuations C[x] to differ, so all of them share E.
//
// Router (sequential demux) recursion: to emit c outputs in order, use
//   h = ceil(c/2) leaf switches, each entered exactly twice (X then Y), and one
//   recursive router of h outputs driving them in the order L0..L_{h-1} L0..L_{h-1}.
//   The 2h - c surplus slots (0 or 1) are pads pointing back to the router entry and
//   sit FIRST, so the last descent is the last real output.
//   Cost: F(1)=0, F(c)=ceil(c/2)+F(ceil(c/2))  ==>  F(c) = c + O(log c);
//   F(N+1) <= N + ceil(log2 N) holds for every N <= 200000 (verified, see md).
#include "doll.h"

#include <vector>

namespace {

std::vector<int> gX, gY;   // switch -(i+1) has exits gX[i] (X) and gY[i] (Y)

int newSwitch() { gX.push_back(0); gY.push_back(0); return (int)gX.size() - 1; }

// Device that emits cont[0..c-1] in order; entered exactly c times per period.
// c == 1 degenerates to a bare pointer (0 switches).
int buildRouter(int c, const std::vector<int> &cont) {
  if (c == 1) return cont[0];
  int h = (c + 1) / 2;                     // leaves, each entered exactly twice
  std::vector<int> leaves(h), leafPtr(h);
  for (int i = 0; i < h; ++i) { leaves[i] = newSwitch(); leafPtr[i] = -(leaves[i] + 1); }
  int root = buildRouter(h, leafPtr);      // driver, entered 2h times
  int pads = 2 * h - c;                    // 0 (c even) or 1 (c odd)
  for (int j = 0; j < 2 * h; ++j) {
    int leaf = j % h;
    int val = (j < pads) ? root : cont[j - pads];   // pad: back to the router entry
    if (j < h) gX[leaves[leaf]] = val;
    else       gY[leaves[leaf]] = val;
  }
  return root;
}

}  // namespace

void create_circuit(int M, std::vector<int> A) {
  const int N = (int)A.size();
  gX.clear();
  gY.clear();                        // idempotent even if the grader calls us twice

  std::vector<int> cont(N + 1);
  for (int j = 0; j < N; ++j) cont[j] = A[j];
  cont[N] = 0;                       // after the last trigger: back to the start

  int entry = buildRouter(N + 1, cont);

  std::vector<int> C(M + 1, entry);  // every continuation goes to the same router
  answer(C, gX, gY);
}
