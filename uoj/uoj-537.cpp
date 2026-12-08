// UOJ #537 / IOI2019 Vision (视觉程序) -- function-style, no main().
//
// Model.  With u = r+c and v = r-c one has the identity
//     max(|du|, |dv|) = |dr| + |dc|
// because max(|a+b|,|a-b|) = |a|+|b|.  So the required predicate is
//     L1 == K   <=>   (L1 >= K) && !(L1 >= K+1),
// and  L1 >= t  <=>  (|du| >= t) || (|dv| >= t).
//
// Exactly two black pixels are guaranteed.  Therefore
//     exists pair with |du| >= t
//       <=>  OR over u of ( A_u  AND  (OR over u' >= u+t of A_u') )
// where A_u = OR of the pixels on diagonal r+c = u: the witness on the second
// diagonal has r+c >= u+t > u, hence is a *different* pixel.  Symmetrically
// for v.  Prefix/suffix ORs make this O(#diagonals) gates instead of
// O(#pairs).
//
// Cost: 2(H+W-1) diagonal ORs + 2(H+W-1) suffix ORs + O(H+W) two-input ANDs
// per threshold <= ~3200 instructions and ~87000 inputs for H=W=200
// (limits: 10000 instructions, 1000000 inputs).

#include <vector>
#include <algorithm>

#if defined(__has_include)
#  if __has_include("vision.h")
#    include "vision.h"
#  endif
#endif

// Redeclared so this file also compiles where vision.h is not on the path.
int add_and(std::vector<int> Ns);
int add_or(std::vector<int> Ns);
int add_xor(std::vector<int> Ns);
int add_not(int N);
void construct_network(int H, int W, int K);

namespace {

// Returns the gate index of "[L1 >= t]" (1 iff some pair has max(|du|,|dv|) >= t),
// or -1 when the predicate is the constant 0 (t larger than the diameter).
int at_least(int t,
             const std::vector<int>& A, const std::vector<int>& SA,
             const std::vector<int>& B, const std::vector<int>& SB) {
    std::vector<int> terms;
    const int nu = (int)A.size(), nv = (int)B.size();
    for (int u = 0; u + t < nu; ++u) terms.push_back(add_and(std::vector<int>{A[u], SA[u + t]}));
    for (int v = 0; v + t < nv; ++v) terms.push_back(add_and(std::vector<int>{B[v], SB[v + t]}));
    if (terms.empty()) return -1;
    return add_or(terms);
}

}  // namespace

void construct_network(int H, int W, int K) {
    const int span = H + W - 2;  // max possible |du| and max possible |dv|

    // Diagonal membership.  du index: u = r+c        in [0, span]
    //                     dv index: v = r-c + (W-1)  in [0, span]
    std::vector<std::vector<int> > du(span + 1), dv(span + 1);
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c) {
            const int id = r * W + c;
            du[r + c].push_back(id);
            dv[r - c + (W - 1)].push_back(id);
        }

    std::vector<int> A(span + 1), B(span + 1);
    for (int i = 0; i <= span; ++i) {
        A[i] = add_or(du[i]);  // never empty: every u in [0,span] is realised
        B[i] = add_or(dv[i]);
    }

    // SA[i] = OR_{i' >= i} A[i'],  SB likewise.
    std::vector<int> SA(span + 2, 0), SB(span + 2, 0);
    for (int i = span; i >= 0; --i) {
        if (i == span) {
            SA[i] = A[i];
            SB[i] = B[i];
        } else {
            SA[i] = add_or(std::vector<int>{A[i], SA[i + 1]});
            SB[i] = add_or(std::vector<int>{B[i], SB[i + 1]});
        }
    }

    const int geK = at_least(K, A, SA, B, SB);
    const int geK1 = (K + 1 <= span) ? at_least(K + 1, A, SA, B, SB) : -1;

    if (geK1 < 0) {
        // L1 can never exceed K (K is the diameter), so L1 == K  <=>  L1 >= K.
        // geK is the last instruction emitted, i.e. already the answer.
        if (geK < 0) {  // unreachable while K <= span; keeps a well-formed network
            add_and(std::vector<int>{0, add_not(0)});  // constant 0
        }
        return;
    }

    // Last instruction = answer = geK AND NOT geK1.
    add_and(std::vector<int>{geK, add_not(geK1)});
}
