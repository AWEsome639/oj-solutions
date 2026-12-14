#include <bits/stdc++.h>
using namespace std;
const int MAXN = 300005;
int ch[MAXN][26], fail[MAXN], maxLen[MAXN], tot;
void insert(const string& w) {
    int u = 0;
    for (char c : w) {
        int x = c - 'a';
        if (!ch[u][x]) ch[u][x] = ++tot;
        u = ch[u][x];
    }
    maxLen[u] = max(maxLen[u], (int)w.size());
}
void build() {
    queue<int> q;
    for (int x = 0; x < 26; x++) if (ch[0][x]) q.push(ch[0][x]);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int x = 0; x < 26; x++) {
            int v = ch[u][x];
            if (v) {
                fail[v] = ch[fail[u]][x];
                maxLen[v] = max(maxLen[v], maxLen[fail[v]]);
                q.push(v);
            } else {
                ch[u][x] = ch[fail[u]][x];
            }
        }
    }
}
int seg[4 * MAXN];
const int INF = 1e9;
void upd(int p, int l, int r, int idx, int val) {
    if (l == r) { seg[p] = min(seg[p], val); return; }
    int mid = (l + r) / 2;
    if (idx <= mid) upd(p*2, l, mid, idx, val);
    else upd(p*2+1, mid+1, r, idx, val);
    seg[p] = min(seg[p*2], seg[p*2+1]);
}
int qry(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return INF;
    if (ql <= l && r <= qr) return seg[p];
    int mid = (l + r) / 2;
    return min(qry(p*2, l, mid, ql, qr), qry(p*2+1, mid+1, r, ql, qr));
}
int main() {
    int L;
    scanf("%d", &L);
    string s;
    cin >> s;
    for (int i = 0; i < L; i++) {
        string w; cin >> w;
        insert(w);
    }
    build();
    int n = s.size();
    for (int i = 0; i <= 4*n; i++) seg[i] = INF;
    vector<int> dp(n + 1, INF);
    dp[0] = 0;
    upd(1, 0, n, 0, 0);
    int u = 0;
    for (int i = 1; i <= n; i++) {
        u = ch[u][s[i-1]-'a'];
        int len = maxLen[u];
        if (len > 0) {
            int l = i - len + 1;
            int best = qry(1, 0, n, l - 1, i);
            if (best < INF) dp[i] = best + 1;
        }
        upd(1, 0, n, i, dp[i]);
    }
    if (dp[n] >= INF) printf("-1\n");
    else printf("%d\n", dp[n]);
    return 0;
}
// Time: O(|s| log n + sum|a_i|), Memory: O(sum|a_i| + n)
