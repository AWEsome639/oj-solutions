#include "combo.h"

#include <string>

namespace {

const char kAlpha[4] = {'A', 'B', 'X', 'Y'};

}  // namespace

// IOI 2018 "Combo".  press(p) returns the length of the longest prefix of the
// hidden string S that occurs in p as a substring.  S[0] never occurs again in
// S, so for i >= 1 we always have S[i] != S[0].
//
// Idea: the three chars other than S[0] are the only candidates left for S[i].
// With the known prefix P (|P| = i, i >= 1) we build a probe that repeats P and
// forces every branch to stop right after a known amount:
//
//   p = P + b | P + c + b | P + c + c | P + c + d | S[0]
//
// Every occurrence of a prefix longer than i has to start at a copy of P.  The
// char right after such a copy decides the branch, and each branch is stopped
// by a following S[0] (which can never equal S[j] for j >= 1).  Hence
//
//   answer == i     -> S[i] == d
//   answer == i + 1 -> S[i] == b
//   answer == i + 2 -> S[i] == c
//
// One character per press, and |p| = 4i + 8 <= 4N for i <= N-2.
std::string guess_sequence(int N) {
  // S[0]: press("AB") >= 1 iff S[0] is 'A' or 'B',
  //       press("AX") >= 1 iff S[0] is 'A' or 'X'.
  bool ab = press("AB") >= 1;
  bool ax = press("AX") >= 1;
  char first = ab ? (ax ? 'A' : 'B') : (ax ? 'X' : 'Y');

  std::string s;
  s += first;

  char cand[3];
  int m = 0;
  for (int t = 0; t < 4; ++t) {
    if (kAlpha[t] != first) cand[m++] = kAlpha[t];
  }

  while (static_cast<int>(s.size()) < N) {
    int i = static_cast<int>(s.size());  // position to determine, 1 <= i <= N-1
    if (i == N - 1) {
      // Last position: a match can never exceed N, so test the candidates one
      // by one (at most two probes).
      char last = cand[2];
      if (press(s + cand[0]) == N) {
        last = cand[0];
      } else if (press(s + cand[1]) == N) {
        last = cand[1];
      }
      s += last;
      continue;
    }

    const char b = cand[0], c = cand[1], d = cand[2];
    std::string p = s;
    p += b;                      // i + 1 if S[i] == b
    p += s; p += c; p += b;      // i + 2 if S[i] == c and S[i+1] == b
    p += s; p += c; p += c;      //                ... and S[i+1] == c
    p += s; p += c; p += d;      //                ... and S[i+1] == d
    p += first;                  // terminator: forces the last branch to stop

    int r = press(p);
    if (r == i + 2) {
      s += c;
    } else if (r == i + 1) {
      s += b;
    } else {
      s += d;
    }
  }
  return s;
}
