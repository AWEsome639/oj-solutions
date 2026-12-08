// UOJ #408 【IOI2018】机械娃娃 (doll) -- function-style, NO main.
//
// Model (see uoj-408b.md):
//  * Every value x is emitted exactly c_x times; C[x] is entered c_x times.
//  * While the ball is "inside" a router all its switches must see an even
//    number of entries, hence a switch tree that gets c_x descents needs c_x
//    padded up to a power of two: 2^d descents, last descent = the real
//    continuation of the last occurrence.
//  * A perfect tree of depth d behaves as a binary counter: descent t takes
//    the branch b_0,b_1,... (b_i = bit i of t), so it reaches leaf rev_d(t).
//    First 2^d - c_x descents are pads that jump back to the router root,
//    the remaining c_x descents are the continuations in order.
#include "doll.h"

#include <vector>

void create_circuit(int M, std::vector<int> A) {
  int N = (int)A.size();
  std::vector<int> C(M + 1, 0);
  std::vector<int> X, Y;

  std::vector<std::vector<int> > occ(M + 1);
  for (int k = 0; k < N; ++k) occ[A[k]].push_back(k);

  if (N > 0) C[0] = A[0];

  for (int x = 1; x <= M; ++x) {
    const std::vector<int> &v = occ[x];
    int c = (int)v.size();
    if (c == 0) { C[x] = 0; continue; }
    // continuation of the i-th occurrence (0-based)
    // cont(i) = A[pos+1] if pos+1 < N else 0
    if (c == 1) {
      int pos = v[0];
      C[x] = (pos + 1 < N) ? A[pos + 1] : 0;
      continue;
    }
    int d = 0;
    while ((1 << d) < c) ++d;
    int leaves = 1 << d;      // 2^d descents
    int pads = leaves - c;    // dummy descents in front

    int s0 = (int)X.size();   // first switch of this router (0-based index)
    int nodes = leaves - 1;
    X.resize(s0 + nodes);
    Y.resize(s0 + nodes);

    // heap indexing: root 0, children 2p+1, 2p+2; depth-d nodes = leaves-1..
    for (int p = 0; p < nodes; ++p) {
      int ch[2] = {2 * p + 1, 2 * p + 2};
      int out[2];
      for (int k = 0; k < 2; ++k) {
        int q = ch[k];
        if (q < nodes) {
          out[k] = -(s0 + q + 1);   // serial number of that switch
        } else {
          int leaf = q - (nodes);   // 0-based leaf index, q>=leaves-1
          // leaf is reached at descent t with leaf = rev_d(t)
          int t = 0;
          for (int b = 0; b < d; ++b)
            if (leaf & (1 << b)) t |= 1 << (d - 1 - b);
          if (t < pads) {
            out[k] = -(s0 + 1);     // pad: jump back to the router root
          } else {
            int pos = v[t - pads];
            out[k] = (pos + 1 < N) ? A[pos + 1] : 0;
          }
        }
      }
      X[s0 + p] = out[0];
      Y[s0 + p] = out[1];
    }
    C[x] = -(s0 + 1);
  }

  answer(C, X, Y);
}
