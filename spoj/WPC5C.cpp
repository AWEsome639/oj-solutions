#include <bits/stdc++.h>
using namespace std;
static vector<int> buildSA(const string &str) {
    int n = (int)str.size();
    int N = n + 1;
    vector<int> s(N);
    for (int i = 0; i < n; ++i) s[i] = (str[i] - 'a') + 1;
    s[n] = 0;
    vector<int> p(N), c(N), cnt(max(300, N), 0);
    for (int i = 0; i < N; ++i) cnt[s[i]]++;
    for (int i = 1; i < 300; ++i) cnt[i] += cnt[i - 1];
    for (int i = N - 1; i >= 0; --i) p[--cnt[s[i]]] = i;
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < N; ++i) {
        if (s[p[i]] != s[p[i - 1]]) ++classes;
        c[p[i]] = classes - 1;
    }
    vector<int> pn(N), cn(N);
    for (int h = 0; (1 << h) < N; ++h) {
        for (int i = 0; i < N; ++i) {
            pn[i] = p[i] - (1 << h);
            if (pn[i] < 0) pn[i] += N;
        }
        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < N; ++i) cnt[c[pn[i]]]++;
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = N - 1; i >= 0; --i) p[--cnt[c[pn[i]]]] = pn[i];
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < N; ++i) {
            pair<int,int> cur = {c[p[i]], c[(p[i] + (1 << h)) % N]};
            pair<int,int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % N]};
            if (cur != prev) ++classes;
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
    }
    vector<int> sa(n);
    for (int i = 1; i < N; ++i) sa[i - 1] = p[i];
    return sa;
}
static vector<int> parent, mn;
static int findp(int x) { while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; }
static void unite(int a, int b) {
    a = findp(a); b = findp(b);
    if (a == b) return;
    parent[b] = a;
    if (mn[b] < mn[a]) mn[a] = mn[b];
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[100005];
    scanf("%s", buf);
    string s = buf;
    if (n == 1) { printf("0\n"); return 0; }
    vector<int> sa = buildSA(s);
    vector<int> rank(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    vector<int> lcp(n, 0);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        int r = rank[i];
        if (r == n - 1) { k = 0; continue; }
        int j = sa[r + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        lcp[r] = k;
        if (k) --k;
    }
    vector<vector<int>> bucket(n + 1);
    for (int r = 0; r < n - 1; ++r) if (lcp[r] > 0) bucket[min(lcp[r], n)].push_back(r);
    parent.resize(n); mn.resize(n);
    for (int i = 0; i < n; ++i) { parent[i] = i; mn[i] = sa[i]; }
    vector<int> ind(n + 1, 0);
    int minRank = n;
    for (int l = n; l >= 1; --l) {
        int pos = n - l;
        if (rank[pos] < minRank) minRank = rank[pos];
        for (int r : bucket[l]) unite(r, r + 1);
        ind[l] = mn[findp(minRank)];
    }
    vector<int> v(ind.begin() + 1, ind.end());
    sort(v.begin(), v.end());
    long long ans = 0;
    for (int i = 0; i < n; ++i) ans += 2LL * v[i] * (2LL * i - n + 1);
    printf("%lld\n", ans);
    return 0;
}
