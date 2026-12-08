// LOJ #10048 -- "Yi Ben Tong 2.2 Exercise 4" Censoring  (original: USACO 2015 Feb Silver)
//
// STATEMENT (full statement: work/easy/loj10048_statement.md)
//   Given strings S and T (lowercase letters, 1 <= |T| <= |S| <= 1e6),
//   repeatedly: find the LEFTMOST occurrence of T in S, delete it, close the
//   gap, repeat until T no longer occurs. Print the final string.
//   time 1000 ms, memory 512 MiB, checker = lines (exact, case sensitive).
//
// ---------------------------------------------------------------------------
// ALGORITHM: KMP prefix function + character stack (one left-to-right pass)
// ---------------------------------------------------------------------------
//   pi[]  : KMP prefix function of T.
//   st[]  : stack of surviving characters.
//   mt[p] : KMP state (length of the longest prefix of T that is a suffix of
//           st[0..p]) right after st[p] was pushed.  This is the extra piece
//           of state that makes deletion O(1) instead of rescanning.
//   j     : current KMP state = longest prefix of T that is a suffix of st.
//
//   For each character c of S:
//     1) advance the KMP automaton with c (standard while/if fallback);
//     2) push c, and push the new state j into mt;
//     3) if j == |T|, the top |T| characters of the stack are exactly T:
//        pop them, then restore j = mt[top of the remaining stack] (0 if empty).
//
// WHY THE POPPED OCCURRENCE IS THE ONE THE STATEMENT ASKS FOR
//   Invariant (induction on i): after i characters, st == f(S[0..i]), where
//   f(X) is the final string of the statement's "delete leftmost T" process
//   applied to X.
//   Lemma 1: if R contains no occurrence of T then every occurrence of T in
//     R+c must end at the last character.  All occurrences ending at the last
//     character have length |T| and therefore are the same suffix, so there is
//     at most one: the suffix of R+c.  Hence it is the leftmost one.
//   Lemma 2: f(Y+c) is obtained by running the leftmost-delete process on Y
//     (the trailing c never creates an earlier occurrence, by Lemma 1 applied
//     at every step) and then, if the reduced Y followed by c ends with T,
//     deleting that suffix once.  That suffix deletion leaves a prefix of the
//     reduced Y, which is reduced again (a substring of a T-free string is
//     T-free).  So at most one deletion happens after each appended character.
//   Base: empty prefix.  Step: by Lemma 2 the only deletion to perform is the
//   suffix one, which is exactly what step 3 does; the restored state mt[top]
//   is, by the stack invariant below, the KMP state of the new top, so the
//   induction continues.
//   KMP invariant: mt[p] is the longest prefix of T that is a suffix of
//   st[0..p]; this is the textbook KMP automaton invariant, preserved by the
//   fallback loop, and restored after a pop by reading mt of the new top.
//   Termination: every deletion removes |T| >= 1 characters, so at most
//   |S|/|T| deletions happen.  The final stack is T-free, which is exactly
//   the stopping condition of the statement.
//
//   Note: it is NOT enough to reset j = 0 after a pop.  The characters on the
//   two sides of a deleted block can already form a partial match of T, and
//   mt[top] is exactly that state (test case "bbaa" / "ba" exercises it:
//   correct "" vs j=0 mutant "ba").
//
// COMPLEXITY: O(|S| + |T|) time (each character is pushed once and popped at
//   most once, KMP fallbacks are amortized O(1)), O(|S| + |T|) memory
//   (~ (|T| + 2|S|) ints + |S| chars ~ 10 MiB at the maximum input).
//
// SUBTASK COVERAGE (judgeInfo.subtasks is null: one full-score group)
//   | condition                    | handled by
//   | 1 <= |T| <= |S| <= 1e6       | int indices (1e6 < 2^31), O(n+m) arrays
//   | lowercase letters only       | plain char equality, no locale tricks
//   | |T| = 1                     | pi build loop is empty; each c pops one
//   | S == T (answer is empty)    | stack becomes empty, one empty line printed
//   | T absent from S             | nothing is ever popped, S printed as is
//   | deletions create new matches| mt[] restoration, cascade works (sample 1)
//
// EDGE CASES CHECKED: S=T; |T|=1; T absent; overlap chains ("aaaa"/"aa");
//   cascade at the deletion boundary ("bbaa"/"ba"); 1e6 identical characters;
//   worst-case KMP fallback (T = a^(m-1) + b, S = a^n).
//
// ASCII only (LOJ submits through atob, non-ASCII comments become garbage).
// No integer shifts, no floating point, no <cmath> functions, no UB.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Returns the final string after repeatedly deleting the leftmost occurrence
// of t, using a KMP automaton + stack as described above.
std::string Censor(const std::string &s, const std::string &t) {
    const int n = static_cast<int>(s.size());
    const int m = static_cast<int>(t.size());

    // pi[i] = length of the longest proper border of t[0..i].
    std::vector<int> pi(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && t[i] != t[j]) j = pi[j - 1];
        if (t[i] == t[j]) ++j;
        pi[i] = j;
    }

    std::string st;                 // surviving characters
    st.reserve(n);
    std::vector<int> mt;            // mt[p] = KMP state after pushing st[p]
    mt.reserve(n);

    int j = 0;                      // KMP state of the current stack
    for (int i = 0; i < n; ++i) {
        const char c = s[i];
        while (j > 0 && c != t[j]) j = pi[j - 1];
        if (c == t[j]) ++j;         // j < m holds here, so t[j] is in range
        st.push_back(c);
        mt.push_back(j);
        if (j == m) {               // top m characters form exactly t
            st.resize(st.size() - m);
            mt.resize(mt.size() - m);
            j = mt.empty() ? 0 : mt.back();   // restore state across the gap
        }
    }
    return st;
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, t;
    if (!(std::cin >> s)) return 0;
    if (!(std::cin >> t)) return 0;

    const std::string ans = Censor(s, t);
    std::fwrite(ans.data(), 1, ans.size(), stdout);
    std::fputc('\n', stdout);       // empty answer still prints one line
    return 0;
}
