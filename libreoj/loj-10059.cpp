// LibreOJ #10059 "Yi Ben Tong 2.4 Exercise 2" Censoring  (USACO 2015 Feb Gold, multi-pattern)
// n patterns, sum|t| <= 1e5; |S| <= 1e5; lowercase letters.
// Repeatedly: find the FIRST occurrence (from the beginning) of any banned word,
// erase it, restart the search from the beginning.  Output the final string.
// Guarantees: (G1) no banned word is a substring of another banned word;
//             (G2) the final string is not empty.
//
// ---------------------------------------------------------------------------
// DERIVATION / PROOF  (why AC-automaton + stack is equivalent to the process)
// ---------------------------------------------------------------------------
// Let an "occurrence" be an interval [l, r) of the current string equal to some t_i.
// (1) By G1, for two occurrences A=[l1,r1), B=[l2,r2) with l1 < l2 we cannot have
//     r2 <= r1: then B would lie inside A, so t_B is a substring of t_A.  Hence
//     l1 < l2  =>  r1 < r2.  So ordering occurrences by start == ordering by end.
//     "Find the first occurrence from the beginning" therefore means: the
//     occurrence whose END is leftmost in the current string.
// (2) Scan left to right and keep the current reduced string in a stack.  Appending
//     one character can create only occurrences that END at that new character.
//     If one exists, delete that suffix.  The remaining stack is a prefix of the
//     previous (occurrence-free) stack, so it is occurrence-free again; thus at most
//     one deletion happens per character, and no earlier occurrence is skipped.
//     Therefore the stack scan deletes exactly the same occurrences, in the same
//     order, as the "restart from the beginning" process (by (1)).
// (3) After a deletion new occurrences may CROSS the seam, and their start may lie
//     inside the remaining prefix (official sample: after deleting "escape" from
//     "begintheescapexecution..." the last 'e' of "the" plus "xecution" forms
//     "execution").  The AC automaton state is "the longest suffix of the current
//     string that is a trie prefix"; restoring it to the state of the remaining
//     prefix and reading the next character captures exactly those crossing matches.
// (4) out[v] = length of the nearest pattern ending on the fail chain of v (0 if none).
//     By G1 at most one pattern ends at any position; the code nevertheless inherits
//     out through fail links, so it does not rely on that simplification.
//
// Complexity: O(26 * nodes + |S|) time, O(26 * nodes) memory,
//             nodes <= sum|t_i| + 1 <= 100001  =>  ~11 MB.
// ---------------------------------------------------------------------------

#include <cmath>
#include <cstdio>
#include <cstring>
#include <queue>
#include <string>
#include <vector>

struct Node {
    int ch[26];
    int fail;
    int out;  // length of the nearest banned word ending here (0 = none)
    Node() : fail(0), out(0) { memset(ch, -1, sizeof(ch)); }
};

static const int MAXLEN = 100000 + 5;

int main() {
    static char buf[MAXLEN];
    if (scanf("%100004s", buf) != 1) return 0;
    std::string s(buf);

    int n;
    if (scanf("%d", &n) != 1) return 0;

    std::vector<Node> tr;
    tr.reserve(100002);
    tr.push_back(Node());  // root

    for (int i = 0; i < n; ++i) {
        if (scanf("%100004s", buf) != 1) break;
        int len = (int)strlen(buf);
        int v = 0;
        for (int j = 0; j < len; ++j) {
            int c = buf[j] - 'a';
            if (tr[v].ch[c] == -1) {
                tr[v].ch[c] = (int)tr.size();
                tr.push_back(Node());
            }
            v = tr[v].ch[c];
        }
        // G1 makes duplicate / nested banned words impossible; keep the length.
        tr[v].out = len;
    }

    // Build the automaton: complete the transition table and the fail links.
    std::queue<int> q;
    for (int c = 0; c < 26; ++c) {
        int u = tr[0].ch[c];
        if (u == -1) {
            tr[0].ch[c] = 0;
        } else {
            tr[u].fail = 0;
            q.push(u);
        }
    }
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        if (tr[v].out == 0) tr[v].out = tr[tr[v].fail].out;
        for (int c = 0; c < 26; ++c) {
            int u = tr[v].ch[c];
            if (u == -1) {
                tr[v].ch[c] = tr[tr[v].fail].ch[c];
            } else {
                tr[u].fail = tr[tr[v].fail].ch[c];
                q.push(u);
            }
        }
    }

    // Scan S, keeping (result string, automaton state after each kept character).
    std::string res;
    res.reserve(s.size());
    std::vector<int> st;
    st.reserve(s.size());

    int cur = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        int c = s[i] - 'a';
        cur = tr[cur].ch[c];
        res.push_back(s[i]);
        st.push_back(cur);
        int L = tr[cur].out;
        if (L > 0) {
            res.resize(res.size() - (size_t)L);
            st.resize(st.size() - (size_t)L);
            cur = st.empty() ? 0 : st.back();
        }
    }

    printf("%s\n", res.c_str());
    return 0;
}
