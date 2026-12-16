#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char inbuf[BUFSIZE];
static int inpos = 0, inlen = 0;

static inline int gc() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, BUFSIZE, stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return (unsigned char)inbuf[inpos++];
}

static bool nextToken(string &out) {
    out.clear();
    int c;
    do { c = gc(); if (c < 0) return false; } while (c <= ' ');
    while (c > ' ') {
        out.push_back((char)c);
        c = gc();
    }
    return true;
}

static int nextInt() {
    int c;
    do { c = gc(); if (c < 0) return -1; } while (c <= ' ');
    int v = 0;
    while (c > ' ') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    return v;
}

static string lit;
static vector<int> pi_;

// Find seg = pat[st .. st+len) inside lit starting at pos. Linear (KMP) worst case.
static int findSeg(const string &pat, int st, int m, int pos, const bool present[256]) {
    int L = (int)lit.size();
    if (m == 0) return pos;
    if (m > L - pos) return -1;
    const char *seg = pat.data() + st;
    if (m == 1) {
        const void *p = memchr(lit.data() + pos, seg[0], (size_t)(L - pos));
        return p ? (int)((const char *)p - lit.data()) : -1;
    }
    for (int i = 0; i < m; i++)
        if (!present[(unsigned char)seg[i]]) return -1;
    const char *txt = lit.data();
    if (m == 2) {
        for (int i = pos; i + 1 < L; i++)
            if (txt[i] == seg[0] && txt[i + 1] == seg[1]) return i;
        return -1;
    }
    pi_.assign(m, 0);
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && seg[i] != seg[j]) j = pi_[j - 1];
        if (seg[i] == seg[j]) j++;
        pi_[i] = j;
    }
    int j = 0;
    for (int i = pos; i < L; i++) {
        char c = txt[i];
        while (j > 0 && c != seg[j]) j = pi_[j - 1];
        if (c == seg[j]) {
            j++;
            if (j == m) return i - m + 1;
        }
    }
    return -1;
}

// Does wildcard pattern pat match the literal string lit?
static bool matchLiteral(const string &pat, const bool present[256]) {
    int n = (int)pat.size();
    int L = (int)lit.size();
    bool startsStar = (pat[0] == '*');
    bool endsStar = (pat[n - 1] == '*');
    // Locate last segment boundaries for anchored-end check.
    // Process segments on the fly; need to know whether current is last.
    // Find the start index of the last segment (if any).
    int totalNeed = 0, cnt = 0;
    for (int i = 0; i < n;) {
        if (pat[i] == '*') { i++; continue; }
        int j = i;
        while (j < n && pat[j] != '*') j++;
        cnt++;
        totalNeed += j - i;
        i = j;
    }
    if (cnt == 0) return true;
    if (totalNeed > L) return false;
    int pos = 0;
    int k = 0;
    for (int i = 0; i < n;) {
        if (pat[i] == '*') { i++; continue; }
        int j = i;
        while (j < n && pat[j] != '*') j++;
        int len = j - i;
        bool anchorStart = (k == 0 && !startsStar);
        bool anchorEnd = (k == cnt - 1 && !endsStar);
        if (anchorStart && anchorEnd) {
            if (len != L) return false;
            return memcmp(lit.data(), pat.data() + i, (size_t)len) == 0;
        }
        if (anchorStart) {
            if (memcmp(lit.data(), pat.data() + i, (size_t)len) != 0) return false;
            pos = len;
        } else if (anchorEnd) {
            int start = L - len;
            if (start < pos) return false;
            return memcmp(lit.data() + start, pat.data() + i, (size_t)len) == 0;
        } else {
            int f = findSeg(pat, i, len, pos, present);
            if (f < 0) return false;
            pos = f + len;
        }
        k++;
        i = j;
    }
    return true;
}

static char solve() {
    int N = nextInt();
    vector<string> s(N);
    for (int i = 0; i < N; i++) nextToken(s[i]);
    bool hasLit = false;
    string L;
    for (int i = 0; i < N; i++) {
        if (s[i].find('*') == string::npos) {
            if (!hasLit) { L = s[i]; hasLit = true; }
            else if (s[i] != L) return 'N';
        }
    }
    if (hasLit) {
        bool present[256];
        memset(present, 0, sizeof(present));
        for (size_t i = 0; i < L.size(); i++) present[(unsigned char)L[i]] = true;
        lit = L;
        for (int i = 0; i < N; i++) {
            if (s[i].find('*') == string::npos) continue;
            if (!matchLiteral(s[i], present)) return 'N';
        }
        return 'Y';
    }
    // All patterns contain '*': common prefix and common suffix must be
    // compatible; a long enough filler between them always gives a witness.
    string P, S;
    for (int i = 0; i < N; i++) {
        const string &t = s[i];
        size_t f = t.find('*');
        size_t l = t.rfind('*');
        if (f > P.size()) P = t.substr(0, f);
        size_t sl = t.size() - (l + 1);
        if (sl > S.size()) S = t.substr(l + 1);
    }
    for (int i = 0; i < N; i++) {
        const string &t = s[i];
        size_t f = t.find('*');
        size_t l = t.rfind('*');
        if (P.compare(0, f, t, 0, f) != 0) return 'N';
        size_t sl = t.size() - (l + 1);
        if (S.compare(S.size() - sl, sl, t, l + 1, sl) != 0) return 'N';
    }
    return 'Y';
}

int main() {
    int T = nextInt();
    if (T < 0) return 0;
    string out;
    out.reserve(64);
    while (T--) {
        out.push_back(solve());
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
// Time: O(total input + N * |literal|) worst case, linear KMP per segment.
// Memory: O(total input)
