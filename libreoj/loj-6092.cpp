// LOJ 6092  "Codeforces Round #418" Renai Circulation (love circulation)
// ---------------------------------------------------------------------
// Task: a string s of length n (n <= 1500) and q <= 200000 queries (m, c).
// For one query we may change at most m characters of s; ask for the maximum
// possible length of the longest run of character c in the resulting string.
//
// Reduction (proof):
//   Fix c and an interval [l, r].  To make the whole interval consist of c we
//   must change every position of the interval whose original character is not
//   c, and changing exactly those positions is sufficient.  Hence
//       cost(l, r) = #{ i in [l, r] : s[i] != c },
//   and the query answer equals  f(m) = max{ r - l + 1 : cost(l, r) <= m }.
//   (>=) Any interval with cost(l, r) <= m can be turned into a run of c of
//        length r - l + 1 using at most m changes.
//   (<=) Take an optimal resulting string and its longest run of c, [l, r].
//        Every position of [l, r] that was not c in s had to be changed (it
//        holds c afterwards, and a change touches one position only), so
//        cost(l, r) <= (total number of changes) <= m.  Thus the run length is
//        at most f(m), and the two bounds meet.
//
//   Computing f: for a fixed c let pref[i] = #{ j <= i : s[j] != c }, so
//   cost(l, r) = pref[r] - pref[l-1] with 0-based half-open [l, r).  For a fixed
//   m, sweep r upwards and keep the smallest l with pref[r] - pref[l] <= m.
//   When r grows by one, pref[r] grows by at most one, so this l never moves
//   left: one monotone pointer per m, O(n) per (c, m).
//
//   f(m) is non-decreasing in m, and once m >= pref[n] the whole string can be
//   turned into c, so all larger m also answer n (no query then touches the
//   uncomputed part of the table).
//
// Complexity: O(26 * n^2) time, which is at most 25 * 1500^2 ~ 5.7e7 simple
// steps because sum over c of pref_c[n] = 25 * n; memory O(26 * n).
// Each query is answered in O(1).  Integers only; no shifts, no modulo, no
// floating point.  m <= n is guaranteed by the statement; the single guard
// m = min(m, n) only keeps the array index in range and is value-exact because
// best[c][n] is already the saturation value n.
//
// Standard input / standard output (judgeInfo has no fileIo).

#include <cstdio>

namespace {

const int MAXN = 1500;

int best[26][MAXN + 1];  // best[c][m] = answer of a query with budget m
char s[MAXN + 2];
int pref[MAXN + 1];

char inbuf[1 << 16];
int inLen = 0, inPos = 0;

int gc() {
    if (inPos == inLen) {
        inLen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inbuf[inPos++];
}

bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    out = v;
    return true;
}

int readLower() {  // next lowercase letter, -1 on EOF
    int c = gc();
    while (c != -1 && (c < 'a' || c > 'z')) c = gc();
    return c;
}

}  // namespace

int main() {
    int n;
    if (!readInt(n) || n <= 0) return 0;
    if (n > MAXN) n = MAXN;  // outside the stated range; keep memory intact

    int got = 0;
    int c = gc();
    while (c != -1 && (c < 'a' || c > 'z')) c = gc();
    while (got < n && c >= 'a' && c <= 'z') {
        s[got] = (char)c;
        ++got;
        c = gc();
    }
    n = got;  // truncated input: answer for the prefix that actually arrived
    if (n == 0) return 0;

    for (int ch = 0; ch < 26; ++ch) {
        const char target = (char)('a' + ch);
        pref[0] = 0;
        for (int i = 1; i <= n; ++i)
            pref[i] = pref[i - 1] + (s[i - 1] != target ? 1 : 0);
        const int total = pref[n];  // changes needed to make the whole string c

        // For m < total, solve with a monotone sliding window.
        for (int m = 0; m < total && m <= n; ++m) {
            int l = 0, longest = 0;
            for (int r = 1; r <= n; ++r) {
                while (pref[r] - pref[l] > m) ++l;
                const int len = r - l;
                if (len > longest) longest = len;
            }
            best[ch][m] = longest;
        }
        // For m >= total the whole string can become c.
        for (int m = total; m <= n; ++m) best[ch][m] = n;
    }

    int q;
    if (!readInt(q) || q <= 0) return 0;
    for (int i = 0; i < q; ++i) {
        int m;
        if (!readInt(m)) break;
        int lc = readLower();
        if (lc < 0) break;
        if (m > n) m = n;  // statement guarantees m <= n; value-exact guard
        printf("%d\n", best[lc - 'a'][m]);
    }
    return 0;
}
