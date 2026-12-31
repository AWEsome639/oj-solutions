#include <bits/stdc++.h>
using namespace std;

static string s;
static int n;
static vector<int> sa, rnk, tmpv, lcp;

// doubling suffix array with counting sort, O(n log n)
static void buildSA() {
    n = (int)s.size();
    sa.assign(n, 0); rnk.assign(n, 0); tmpv.assign(n, 0);
    int K = 256;
    vector<int> cnt(max(K, n) + 1, 0);
    for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < K; i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) sa[--cnt[(unsigned char)s[i]]] = i;

    rnk[sa[0]] = 0;
    for (int i = 1; i < n; i++) rnk[sa[i]] = rnk[sa[i - 1]] + (s[sa[i]] != s[sa[i - 1]]);
    for (int len = 1; ; len <<= 1) {
        if (rnk[sa[n - 1]] == n - 1) break;
        int m = rnk[sa[n - 1]] + 1;
        // sort by second key: shift
        vector<int> sa2(n);
        int p = 0;
        for (int i = n - len; i < n; i++) sa2[p++] = i;
        for (int i = 0; i < n; i++) if (sa[i] >= len) sa2[p++] = sa[i] - len;
        cnt.assign(m, 0);
        for (int i = 0; i < n; i++) cnt[rnk[i]]++;
        for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[rnk[sa2[i]]]] = sa2[i];
        // new ranks
        tmpv[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            int a = sa[i - 1], b = sa[i];
            bool diff;
            if (rnk[a] != rnk[b]) diff = true;
            else {
                int ra = (a + len < n) ? rnk[a + len] : -1;
                int rb = (b + len < n) ? rnk[b + len] : -1;
                diff = (ra != rb);
            }
            tmpv[b] = tmpv[a] + (diff ? 1 : 0);
        }
        rnk.swap(tmpv);
    }
}

static void buildLCP() {
    lcp.assign(n, 0);
    vector<int> pos(n);
    for (int i = 0; i < n; i++) pos[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++) {
        int r = pos[i];
        if (r > 0) {
            int j = sa[r - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[r] = h;
            if (h) h--;
        } else {
            h = 0;
            lcp[r] = 0;
        }
    }
}

int main() {
    while (getline(cin, s)) {
        while (!s.empty() && (s.back() == '\r' || s.back() == '\n' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
        if (s.empty()) continue;
        buildSA();
        buildLCP();
        long long cnt26[26];
        memset(cnt26, 0, sizeof(cnt26));
        for (int r = 0; r < n; r++) {
            long long add = (long long)n - sa[r] - lcp[r];
            if (add > 0) cnt26[s[sa[r]] - 'a'] += add;
        }
        for (int c = 0; c < 26; c++) {
            if (c) putchar(' ');
            printf("%lld", cnt26[c]);
        }
        putchar('\n');
    }
    return 0;
}
