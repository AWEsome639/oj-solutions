// LOJ 10106 - "Word Game" (Yi Ben Tong 3.7 Example 2)
//
// PROBLEM
//   T test cases. Each case has N words over 'a'..'z'. Is there an ordering of
//   ALL N words such that the last letter of each word equals the first letter
//   of the next one? Print "Ordering is possible." or "The door cannot be
//   opened.".  N <= 1e5, |word| <= 1000, no subtasks, 1000 ms / 32 MiB.
//
// MODEL
//   Map a word w to a directed edge  w[0] -> w[last]  on the 26 letters.
//   An ordering that uses every word exactly once is exactly an Euler trail of
//   this directed multigraph (a trail may share vertices; edges are the words).
//   So the question is: does the multigraph have an Euler trail?
//
// THEOREM (directed Euler trail, multigraph with possible self loops)
//   Let V+ be the letters with nonzero degree. An Euler trail exists iff
//     (C) the underlying undirected graph induced by V+ is connected,
//     (D) for every v in V+: outdeg(v) - indeg(v) in {-1, 0, +1}, and
//         #{v : outdeg-indeg = +1} = #{v : outdeg-indeg = -1} <= 1.
//   (D) with both counts 1 means open trail; both counts 0 means the trail is
//   closed (Euler circuit). With N >= 1 at least one edge exists, so the
//   closed case is nondegenerate.
//
// PROOF
//   Necessity. Walking the trail, every time it enters a vertex it leaves it
//   again, except at the first vertex (leaves one extra time => +1) and the
//   last one (enters one extra time => -1); hence (D), and the used edges form
//   one connected structure, hence (C).
//   Sufficiency. Symmetric difference argument / Hierholzer:
//   * Closed case (all balanced): start at any vertex of V+ and keep following
//     unused edges until stuck. Because every vertex is balanced, whenever the
//     walk enters a vertex (other than the start) it also has an unused edge out
//     of it; hence the walk can only get stuck back at the start, and it is a
//     closed walk. If it does not use all edges, connectivity and "the used
//     part is balanced" imply some vertex x of the closed walk still has an
//     unused edge; splice the closed walk found from x into the first one.
//     Induction on the number of edges gives an Euler circuit through all of
//     them.
//   * Open case (one +1 vertex s, one -1 vertex e): add the artificial edge
//     e -> s; now every vertex is balanced and (C) still holds, so by the
//     closed case an Euler circuit exists; deleting the artificial edge from it
//     yields an Euler trail of all original edges from s to e.
//   Therefore (C) and (D) are exactly the answer.
//
// CHECKING THE CONDITIONS
//   * (C) with a disjoint-set union over the 26 letters (only letters used by
//     some word are considered; self loops do not matter).
//   * (D) by scanning the 26 degree differences. Note sum of all differences
//     is 0, so when every difference is in {-1,0,1} the two counts are equal
//     automatically; the code still compares them because that is the direct
//     statement of the theorem (the comparison is redundant, not harmful).
//
// COMPLEXITY
//   O(total input length + 26 * T) time, O(1) extra memory. Only the first and
//   last character of each word is consumed, so |word| <= 1000 costs no memory.
//
// INPUT ROBUSTNESS
//   Tokens, not lines: all integers/words are read from a buffered token
//   scanner, so a test whose word list is split over any number of lines is
//   parsed identically. No file I/O (judgeInfo.fileIo = null).

#include <cstdio>

namespace {

const int LET = 26;

int par[LET];
int rnk[LET];
int indeg[LET];
int outdeg[LET];
bool used[LET];

int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

void unite(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a == b) return;
    if (rnk[a] < rnk[b]) {
        int t = a;
        a = b;
        b = t;
    }
    par[b] = a;
    if (rnk[a] == rnk[b]) ++rnk[a];
}

const int BUFSZ = 1 << 16;
char buf[BUFSZ];
int bufLen = 0;
int bufPos = 0;

int getChar() {
    if (bufPos == bufLen) {
        bufLen = (int)std::fread(buf, 1, BUFSZ, stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return (unsigned char)buf[bufPos++];
}

// Reads the next non-negative integer. Returns false on EOF.
bool readInt(int &out) {
    int c = getChar();
    while (c != -1 && (c < '0' || c > '9')) c = getChar();
    if (c == -1) return false;
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = getChar();
    }
    out = v;
    return true;
}

// Reads the next lowercase word; stores its first and last letter (0..25).
// Returns false on EOF.
bool readWord(int &first, int &last) {
    int c = getChar();
    while (c != -1 && (c < 'a' || c > 'z')) c = getChar();
    if (c == -1) return false;
    first = last = c - 'a';
    c = getChar();
    while (c >= 'a' && c <= 'z') {
        last = c - 'a';
        c = getChar();
    }
    return true;
}

}  // namespace

int main() {
    int t = 0;
    if (!readInt(t)) return 0;

    for (int tc = 0; tc < t; ++tc) {
        int n = 0;
        if (!readInt(n)) break;

        for (int v = 0; v < LET; ++v) {
            par[v] = v;
            rnk[v] = 0;
            indeg[v] = 0;
            outdeg[v] = 0;
            used[v] = false;
        }

        for (int i = 0; i < n; ++i) {
            int a = 0;
            int b = 0;
            if (!readWord(a, b)) break;
            ++outdeg[a];
            ++indeg[b];
            used[a] = true;
            used[b] = true;
            unite(a, b);
        }

        bool ok = true;
        int startCount = 0;   // #vertices with outdeg - indeg = +1
        int endCount = 0;     // #vertices with outdeg - indeg = -1
        int root = -1;
        for (int v = 0; v < LET; ++v) {
            if (!used[v]) continue;
            if (root < 0) {
                root = findRoot(v);
            } else if (findRoot(v) != root) {
                ok = false;  // condition (C) violated
            }
            int d = outdeg[v] - indeg[v];
            if (d == 1) {
                ++startCount;
            } else if (d == -1) {
                ++endCount;
            } else if (d != 0) {
                ok = false;  // |outdeg - indeg| >= 2
            }
        }
        if (startCount != endCount || startCount > 1) ok = false;

        std::puts(ok ? "Ordering is possible." : "The door cannot be opened.");
    }
    return 0;
}
