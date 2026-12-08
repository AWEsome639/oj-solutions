// UOJ #408 【IOI2018】机械娃娃 (doll) -- function style, NO main.
//
// Idea (see uoj-408c.md for the full argument):
//   A value x that occurs c times needs a "sequential router": c arrivals must
//   leave it through c continuations in order.  A binary tree of depth d costs
//   2^d - 1 switches, i.e. up to 2c-1 -- that is the S blow-up.
//   Replace it by a PAIRING recursion: put c continuations on ceil(c/2) leaf
//   switches, each leaf used twice (first lap -> X, second lap -> Y), and let a
//   single recursive router of ceil(c/2) outputs drive the leaves in the cyclic
//   order L0..L_{h-1} L0..L_{h-1}  (it is entered 2h times, and any device
//   returns to its all-X state after its own c entries, so two laps are legal).
//   The one surplus descent of an odd c is a PAD: it points back to the router's
//   own entry switch, which is exactly what keeps every switch at even entries.
//   Cost: F(c) = ceil(c/2) + F(ceil(c/2)), F(1)=0  ==>  F(c) <= c + O(log c).
#include "doll.h"

#include <vector>

namespace {

std::vector<int> gX, gY;   // switch -(i+1) has exits gX[i] (X) and gY[i] (Y)

int newSwitch() { gX.push_back(0); gY.push_back(0); return (int)gX.size() - 1; }

// Build a device that emits cont[0..c-1] in order.  Every pointer uses the final
// encoding: switch -(i+1), trigger 1..M, start 0.  Returns the entry pointer.
int buildRouter(int c, const std::vector<int> &cont) {
  if (c == 1) return cont[0];
  if (c == 2) {
    int s = newSwitch();
    gX[s] = cont[0];
    gY[s] = cont[1];
    return -(s + 1);
  }
  int h = (c + 1) / 2;                     // leaves; each is entered exactly twice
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
  gY.clear();          // idempotent even if the grader calls us more than once
  std::vector<int> C(M + 1, 0), X, Y;

  std::vector<std::vector<int> > occ(M + 1);
  for (int k = 0; k < N; ++k) occ[A[k]].push_back(k);

  if (N > 0) C[0] = A[0];

  for (int x = 1; x <= M; ++x) {
    const std::vector<int> &v = occ[x];
    int c = (int)v.size();
    if (c == 0) { C[x] = 0; continue; }
    std::vector<int> cont(c);
    for (int i = 0; i < c; ++i) {
      int pos = v[i];
      cont[i] = (pos + 1 < N) ? A[pos + 1] : 0;
    }
    C[x] = buildRouter(c, cont);                      // c==1: a bare pointer
  }

  X = gX;
  Y = gY;
  answer(C, X, Y);
}
