// UOJ #693 【UR #23】地铁规划  (interactive, function-style)
// requires: subway.h  ->  void init(int,int,int); int solve(int);
// merge(x) / undo() / check(x) provided by grader.
//
// Task: edge sequence e[1..m]; for every l (in increasing order) return the largest
// r such that the graph spanned by e[l..r] is a forest.
// The interactor only supports a stack of merges (undo removes the newest merge),
// so the sliding window is a QUEUE over a single stack:
//   elements are tagged A (front part, stored in decreasing index order so that the
//   front sits on top of the stack) or B (back buffer, increasing order).
//   when popping the front we only lift lowbit(|A|) A-elements to the top
//   (binary-counter / "two stacks in one" amortisation) => O(m log m) merges.

#include "subway.h"
#include <vector>
#include <algorithm>

namespace {

std::vector<int> stk;   // bottom -> top; +x : B class edge x ; -x : A class edge x
int cntA = 0;           // number of A class edges currently inside stk
int rg = 0;             // largest edge index currently merged
int mm = 0;             // m

inline void pushB(int x) { merge(x); stk.push_back(x); }
inline void pushA(int x) { merge(x); stk.push_back(-x); ++cntA; }

// physically drop the current window front (the smallest merged edge index).
void popFront() {
    std::vector<int> tA, tB;
    int lb = cntA & -cntA;          // lowest set bit of |A|
    int want = lb ? lb : 1;
    while (!stk.empty() && (int)tA.size() < want) {
        int x = stk.back();
        stk.pop_back();
        undo();
        if (x > 0) tB.push_back(x);         // popped in decreasing index order
        else { tA.push_back(-x); --cntA; }  // popped in increasing index order
    }
    if (tA.empty()) {                        // no A class existed: convert all of B
        tA.assign(tB.rbegin(), tB.rend());   // now increasing: front, front+1, ...
        tB.clear();
        cntA = 0;
    }
    // tA[0] is the window front: already undone, simply drop it.
    // put B back first (it stays below), then the A part in reverse so the new
    // front ends up on top of the stack.
    for (int i = (int)tB.size() - 1; i >= 0; --i) pushB(tB[i]);
    for (int i = (int)tA.size() - 1; i >= 1; --i) pushA(tA[i]);
}

} // namespace

void init(int n, int m, int lim) {
    (void)n; (void)lim;
    mm = m;
    stk.clear();
    stk.reserve(m + 1);
    cntA = 0;
    rg = 0;
}

int solve(int l) {
    (void)mm;
    // the window kept from the previous round is [l-1, rg]; drop edge l-1.
    if (l > 1 && !stk.empty()) popFront();
    // extend to the right while [l, x] stays a forest.
    while (rg < mm) {
        if (!check(rg + 1)) break;
        pushB(rg + 1);
        ++rg;
    }
    return rg;
}
