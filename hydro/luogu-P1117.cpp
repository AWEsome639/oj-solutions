#include <bits/stdc++.h>
using namespace std;

struct SuffixArray {
    int n;
    vector<int> sa, rankv, lcp;
    vector<vector<int>> st;
    vector<int> lg;

    SuffixArray() {}
    SuffixArray(const string &s) { build(s); }

    void build(const string &s) {
        n = (int)s.size();
        sa.assign(n, 0);
        rankv.assign(n, 0);
        if (n == 0) return;

        vector<int> x(n), y(n), tmp(n);
        int m = max(256, n);
        vector<int> cnt(m, 0);

        for (int i = 0; i < n; ++i) cnt[(unsigned char)s[i]]++;
        for (int i = 1; i < 256; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) {
            sa[--cnt[(unsigned char)s[i]]] = i;
        }
        for (int i = 0; i < n; ++i) x[i] = (unsigned char)s[i];

        int classes = 256;
        for (int k = 1; k < n; k <<= 1) {
            int p = 0;
            for (int i = n - k; i < n; ++i) y[p++] = i;
            for (int i = 0; i < n; ++i) {
                if (sa[i] >= k) y[p++] = sa[i] - k;
            }

            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int i = 0; i < n; ++i) cnt[x[y[i]]]++;
            for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; --i) {
                int v = y[i];
                sa[--cnt[x[v]]] = v;
            }

            tmp[sa[0]] = 0;
            int nc = 1;
            for (int i = 1; i < n; ++i) {
                int a = sa[i - 1], b = sa[i];
                int a2 = (a + k < n) ? x[a + k] : -1;
                int b2 = (b + k < n) ? x[b + k] : -1;
                if (x[a] != x[b] || a2 != b2) ++nc;
                tmp[b] = nc - 1;
            }
            x.swap(tmp);
            classes = nc;
            if (classes == n) break;
        }

        for (int i = 0; i < n; ++i) rankv[sa[i]] = i;

        lcp.assign(max(0, n - 1), 0);
        int h = 0;
        for (int i = 0; i < n; ++i) {
            int r = rankv[i];
            if (r == n - 1) {
                h = 0;
                continue;
            }
            int j = sa[r + 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            lcp[r] = h;
            if (h > 0) --h;
        }

        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;

        int K = lg[max(0, n - 1)] + 1;
        st.assign(K, vector<int>(max(0, n - 1), 0));
        if (n >= 2) {
            for (int i = 0; i < n - 1; ++i) st[0][i] = lcp[i];
            for (int k = 1; k < K; ++k) {
                int len = 1 << (k - 1);
                for (int i = 0; i + (len << 1) <= n - 1; ++i) {
                    st[k][i] = min(st[k - 1][i], st[k - 1][i + len]);
                }
            }
        }
    }

    int lcp_query(int i, int j) const {
        if (i == j) return n - i;
        int r1 = rankv[i], r2 = rankv[j];
        if (r1 > r2) swap(r1, r2);
        int len = r2 - r1;
        int k = lg[len];
        return min(st[k][r1], st[k][r2 - (1 << k)]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        int n = (int)s.size();

        SuffixArray fwd(s);
        string rev(s.rbegin(), s.rend());
        SuffixArray bwd(rev);

        vector<long long> diffL(n + 2, 0), diffR(n + 2, 0);

        for (int L = 1; 2 * L <= n; ++L) {
            for (int p = 0; p + L < n; p += L) {
                int a = fwd.lcp_query(p, p + L);
                if (a > L) a = L;

                int b = 0;
                if (p > 0) {
                    b = bwd.lcp_query(n - 1 - (p - 1), n - 1 - (p + L - 1));
                    if (b > L - 1) b = L - 1;
                }

                if (a + b >= L) {
                    int lo = p - b;
                    int hi = p - (L - a);
                    if (lo <= hi) {
                        ++diffL[lo];
                        --diffL[hi + 1];
                        ++diffR[lo + 2 * L - 1];
                        --diffR[hi + 2 * L];
                    }
                }
            }
        }

        vector<long long> g(n + 1, 0), f(n + 1, 0);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diffL[i];
            g[i] = cur;
        }
        cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diffR[i];
            f[i] = cur;
        }

        long long ans = 0;
        for (int i = 0; i + 1 < n; ++i) {
            ans += f[i] * g[i + 1];
        }
        cout << ans << '\n';
    }
    return 0;
}
