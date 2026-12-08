// ===========================================================================
// LOJ 10049 "Phone List" (original POJ 3630)
// displayId = 10049, API id = 10049; AC 2210 / sub 6614 = 33.42% (2026-12-05)
// Limits: 1000 ms / 512 MiB, checker = lines, caseSensitive.
//
// STATEMENT
//   T test cases. Each case: n strings (digits only, each length <= 10,
//   leading zeros allowed => read as strings, never as integers).
//   If there exist two strings S, T with S a prefix of T, print "NO";
//   otherwise print "YES". Note the output is INVERTED w.r.t. intuition:
//   conflict => NO, no conflict => YES.
//   Prefix is inclusive of the string itself, so two identical numbers
//   also form a conflict (standard POJ 3630 ruling: a duplicate number is
//   a prefix of the other one).
//
// ALGORITHM
//   Sort each case's n strings in lexicographic order, then inspect only the
//   n-1 adjacent pairs (a[i], a[i+1]). The case is a conflict iff some a[i]
//   is a prefix of a[i+1] (equality allowed).
//
// CORRECTNESS PROOF
//   Let A[0..n-1] be the sorted array (lexicographic; a string precedes its
//   own proper extensions).
//   Lemma 1 (adjacent is enough). If some i < j has A[i] a prefix of A[j],
//   then some k has A[k] a prefix of A[k+1].
//   Proof. Choose the minimal j' > i such that A[i] is a prefix of A[j'].
//     If j' = i+1 we are done. Otherwise set P = A[i], Q = A[i+1].
//     Sorting gives P <= Q <= A[j']. Minimality of j' means Q does NOT have
//     P as a prefix (else Q would be a smaller candidate). Q cannot be a
//     proper prefix of P either, since that would give Q < P. Hence there is
//     a position p < min(|P|,|Q|) with Q[p] != P[p]; because Q >= P we get
//     Q[p] > P[p]. Since A[j'] has prefix P, A[j'][p] = P[p] < Q[p], which
//     yields A[j'] < Q -- contradicting A[j'] >= Q. So j' = i+1.   QED
//   Lemma 2. If an adjacent pair has a prefix relation, the answer is NO.
//   Conclusion: "a prefix pair exists" <=> "an adjacent prefix pair exists",
//   so sorting plus one adjacent scan is both sound and complete.
//
// DUPLICATES
//   When a[i] == a[i+1], the lengths are equal and compare() returns 0, so it
//   is a conflict. This matches the standard trie solution, where "the end
//   node already existed" (i.e. the very same string was inserted before) is
//   a conflict too.
//
// RELATION TO TRIE
//   After sorting, strings sharing a prefix form one contiguous block, so the
//   adjacent scan is equivalent to the trie test "walked through a terminal
//   node" or "the end node already exists". The sorting version is chosen for
//   brevity and because it needs no memory pool.
//
// COMPLEXITY
//   O(n log n * L) per case with L <= 10, so O(T * n log n * L) overall;
//   T <= 40, n <= 1e4 => at most 4e5 string comparisons. Space O(n * L).
// ===========================================================================
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace io {

static const int IB = 1 << 16;
static char ib[IB];
static int ip = 0, in = 0;

static inline int gc() {
    if (ip == in) {
        in = (int)fread(ib, 1, IB, stdin);
        ip = 0;
        if (in <= 0) return -1;
    }
    return (unsigned char)ib[ip++];
}

static inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) return false;
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    x = v;
    return true;
}

// Read one token. The statement guarantees digit strings; reading any run of
// non-space bytes keeps the parser independent of the character set.
static inline bool readToken(std::string &s) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) return false;
    s.clear();
    while (c > ' ') {
        s.push_back((char)c);
        c = gc();
    }
    return true;
}

}  // namespace io

int main() {
    int T = 0;
    if (!io::readInt(T)) return 0;

    std::vector<std::string> a;
    std::string out;
    out.reserve((size_t)T * 4 + 8);

    for (int tc = 0; tc < T; ++tc) {
        int n = 0;
        if (!io::readInt(n)) return 0;
        a.clear();
        a.resize((size_t)n);
        for (int i = 0; i < n; ++i) {
            if (!io::readToken(a[i])) return 0;
        }

        std::sort(a.begin(), a.end());

        bool conflict = false;
        for (int i = 0; i + 1 < n && !conflict; ++i) {
            const std::string &s = a[i];
            const std::string &t = a[i + 1];
            // s is a prefix of t  <=>  |s| <= |t| and t[0..|s|) == s
            // (equality included, which is the duplicate-number case)
            if (s.size() <= t.size() && t.compare(0, s.size(), s) == 0) {
                conflict = true;
            }
        }
        out += conflict ? "NO\n" : "YES\n";
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
