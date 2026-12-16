#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m;
vector<string> a;

// O(N log N) suffix array by prefix doubling + counting sort.
vector<int> build_sa(const vector<int>& s, int sigma) {
    int N = (int)s.size();
    vector<int> sa(N), rnk(N), tmp(N), y(N);
    vector<int> cnt(max(N, sigma) + 1, 0);
    fill(cnt.begin(), cnt.begin() + sigma, 0);
    for (int i = 0; i < N; i++) cnt[s[i]]++;
    for (int i = 1; i < sigma; i++) cnt[i] += cnt[i - 1];
    for (int i = N - 1; i >= 0; i--) sa[--cnt[s[i]]] = i;
    int cls = 1;
    rnk[sa[0]] = 0;
    for (int i = 1; i < N; i++) {
        if (s[sa[i]] != s[sa[i - 1]]) cls++;
        rnk[sa[i]] = cls - 1;
    }
    for (int k = 1; k < N && cls < N; k <<= 1) {
        int p = 0;
        for (int i = N - k; i < N; i++) y[p++] = i;
        for (int i = 0; i < N; i++) if (sa[i] >= k) y[p++] = sa[i] - k;
        fill(cnt.begin(), cnt.begin() + cls, 0);
        for (int i = 0; i < N; i++) cnt[rnk[y[i]]]++;
        for (int i = 1; i < cls; i++) cnt[i] += cnt[i - 1];
        for (int i = N - 1; i >= 0; i--) sa[--cnt[rnk[y[i]]]] = y[i];
        tmp[sa[0]] = 0;
        int ncls = 1;
        for (int i = 1; i < N; i++) {
            int u = sa[i - 1], v = sa[i];
            int u1 = rnk[u], u2 = (u + k < N ? rnk[u + k] : -1);
            int v1 = rnk[v], v2 = (v + k < N ? rnk[v + k] : -1);
            if (u1 != v1 || u2 != v2) ncls++;
            tmp[v] = ncls - 1;
        }
        rnk.swap(tmp);
        cls = ncls;
    }
    return sa;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n >> m)) return 0;
    a.resize(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    // prev holds ids of vertical column segments of length h-1,
    // laid out as (n-h+2) rows x m columns.
    int prevRows = n;
    vector<int> prev((size_t)n * m);
    for (int r = 0; r < n; r++)
        for (int c = 0; c < m; c++)
            prev[(size_t)r * m + c] = a[r][c] - 'A';
    int prevK = 26;

    ll answer = 0;
    for (int h = 1; h <= n; h++) {
        int R = n - h + 1;
        vector<int> cur((size_t)R * m);
        int K;
        if (h == 1) {
            for (int r = 0; r < R; r++)
                for (int c = 0; c < m; c++)
                    cur[(size_t)r * m + c] = a[r][c] - 'A';
            K = prevK;
        } else {
            int tot = R * m;
            vector<int> key1(tot), key2(tot), idx(tot), tmpi(tot);
            for (int r = 0; r < R; r++) {
                for (int c = 0; c < m; c++) {
                    int t = r * m + c;
                    key1[t] = prev[(size_t)r * m + c];
                    key2[t] = a[r + h - 1][c] - 'A';
                }
            }
            // stable counting sort by key2 then key1 -> lex order of (key1,key2)
            int cnt2[26] = {0};
            for (int t = 0; t < tot; t++) cnt2[key2[t]]++;
            int sum = 0;
            for (int v = 0; v < 26; v++) { int cu = cnt2[v]; cnt2[v] = sum; sum += cu; }
            for (int t = 0; t < tot; t++) idx[cnt2[key2[t]]++] = t;
            vector<int> cnt1(prevK, 0);
            for (int t = 0; t < tot; t++) cnt1[key1[t]]++;
            sum = 0;
            for (int v = 0; v < prevK; v++) { int cu = cnt1[v]; cnt1[v] = sum; sum += cu; }
            for (int t = 0; t < tot; t++) tmpi[cnt1[key1[idx[t]]]++] = idx[t];
            int newK = 0;
            int last1 = -1, last2 = -1;
            for (int i = 0; i < tot; i++) {
                int t = tmpi[i];
                if (key1[t] != last1 || key2[t] != last2) {
                    newK++;
                    last1 = key1[t]; last2 = key2[t];
                }
                cur[t] = newK - 1;
            }
            K = newK;
        }
        prev.swap(cur);
        prevK = K;

        // concatenate R sequences of length m with a common separator K
        int T = R * (m + 1);
        vector<int> s(T);
        for (int r = 0; r < R; r++) {
            int base = r * (m + 1);
            for (int c = 0; c < m; c++) s[base + c] = prev[(size_t)r * m + c];
            s[base + m] = K;
        }
        vector<int> sa = build_sa(s, K + 1);
        vector<int> rk(T);
        for (int i = 0; i < T; i++) rk[sa[i]] = i;
        vector<int> lcp(T, 0);
        int hh = 0;
        for (int i = 0; i < T; i++) {
            int r = rk[i];
            if (r == 0) continue;
            int j = sa[r - 1];
            while (i + hh < T && j + hh < T && s[i + hh] == s[j + hh]) hh++;
            lcp[r] = hh;
            if (hh) hh--;
        }
        for (int k = 0; k < T; k++) {
            int pos = sa[k];
            int c = pos % (m + 1);
            if (c == m) continue; // separator-starting suffix
            int L = m - c;
            int dup = lcp[k] < L ? lcp[k] : L;
            answer += (ll)(L - dup);
        }
    }
    cout << answer << "\n";
    return 0;
}
