#include <bits/stdc++.h>
using namespace std;

static string s;
static int n;

static vector<int> sa, xr, yr, cc;

static void build_SA() {
    n = (int)s.size();
    int m = 256;
    sa.assign(n, 0);
    xr.assign(n, 0);
    yr.assign(n, 0);
    cc.assign(max(m, n) + 2, 0);
    for (int i = 0; i < n; ++i) ++cc[xr[i] = (unsigned char)s[i]];
    for (int i = 1; i < m; ++i) cc[i] += cc[i - 1];
    for (int i = n - 1; i >= 0; --i) sa[--cc[xr[i]]] = i;
    for (int k = 1; k < n; k <<= 1) {
        int p = 0;
        for (int i = n - k; i < n; ++i) yr[p++] = i;
        for (int i = 0; i < n; ++i)
            if (sa[i] >= k) yr[p++] = sa[i] - k;
        for (int i = 0; i < m; ++i) cc[i] = 0;
        for (int i = 0; i < n; ++i) ++cc[xr[yr[i]]];
        for (int i = 1; i < m; ++i) cc[i] += cc[i - 1];
        for (int i = n - 1; i >= 0; --i) sa[--cc[xr[yr[i]]]] = yr[i];
        swap(xr, yr);
        p = 1;
        xr[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a1 = yr[sa[i]], b1 = (sa[i] + k < n) ? yr[sa[i] + k] : -1;
            int a2 = yr[sa[i - 1]], b2 = (sa[i - 1] + k < n) ? yr[sa[i - 1] + k] : -1;
            xr[sa[i]] = (a1 == a2 && b1 == b2) ? p - 1 : p++;
        }
        if (p >= n) { m = p; break; }
        m = p;
    }
}

int main() {
    {
        static char buf[1 << 20];
        size_t got;
        while ((got = fread(buf, 1, sizeof(buf), stdin)) > 0)
            s.append(buf, got);
    }
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ' || s.back() == '\t'))
        s.pop_back();
    size_t st = 0;
    while (st < s.size() && (s[st] == ' ' || s[st] == '\t' || s[st] == '\n' || s[st] == '\r')) ++st;
    if (st) s.erase(0, st);
    n = (int)s.size();
    if (n <= 1) { printf("0\n"); return 0; }

    build_SA();

    vector<int> rk(n), h(n);
    for (int i = 0; i < n; ++i) rk[sa[i]] = i;
    int k = 0;
    for (int i = 0; i < n; ++i) {
        if (rk[i] == 0) { k = 0; continue; }
        int j = sa[rk[i] - 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        h[rk[i]] = k;
        if (k) --k;
    }

    int len = n - 1;
    if (len <= 0) { printf("0\n"); return 0; }
    vector<int> nle(len + 2, 0);
    {
        vector<int> stk;
        stk.reserve(len + 1);
        for (int i = len; i >= 1; --i) {
            while (!stk.empty() && h[stk.back()] > h[i]) stk.pop_back();
            nle[i] = stk.empty() ? (len + 1) : stk.back();
            stk.push_back(i);
        }
    }
    long long tot = 0;
    {
        vector<int> stk;
        stk.reserve(len + 1);
        for (int i = 1; i <= len; ++i) {
            while (!stk.empty() && h[stk.back()] >= h[i]) stk.pop_back();
            int prv = stk.empty() ? 0 : stk.back();
            tot += (long long)h[i] * (long long)(i - prv) * (long long)(nle[i] - i);
            stk.push_back(i);
        }
    }

    long long sumlen = (long long)n * (long long)(n + 1) / 2;
    long long ans = (long long)(n - 1) * sumlen - 2LL * tot;
    printf("%lld\n", ans);
    return 0;
}
