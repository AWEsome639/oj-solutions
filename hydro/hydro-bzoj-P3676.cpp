#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 300000 + 5;
int nxt[MAXN][26];
int plen[MAXN], linkP[MAXN];
long long occ[MAXN];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    memset(nxt, 0, sizeof(nxt));
    plen[0] = -1; linkP[0] = 0;
    plen[1] = 0; linkP[1] = 0;
    int nodes = 2;
    int last = 1;
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        int cur = last;
        while (true) {
            int curlen = plen[cur];
            int pos = i - 1 - curlen;
            if (pos >= 0 && s[pos] == s[i]) break;
            cur = linkP[cur];
        }
        if (nxt[cur][c]) {
            last = nxt[cur][c];
        } else {
            int now = nodes++;
            plen[now] = plen[cur] + 2;
            if (plen[now] == 1) linkP[now] = 1;
            else {
                int q = linkP[cur];
                while (true) {
                    int qlen = plen[q];
                    int pos = i - 1 - qlen;
                    if (pos >= 0 && s[pos] == s[i]) break;
                    q = linkP[q];
                }
                linkP[now] = nxt[q][c];
            }
            nxt[cur][c] = now;
            last = now;
        }
        occ[last]++;
    }
    vector<int> cntLen(n + 1, 0);
    for (int i = 2; i < nodes; i++) cntLen[plen[i]]++;
    for (int i = 1; i <= n; i++) cntLen[i] += cntLen[i - 1];
    vector<int> order(nodes - 2);
    for (int i = nodes - 1; i >= 2; i--) order[--cntLen[plen[i]]] = i;
    ll ans = 0;
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int v = order[idx];
        if ((ll)plen[v] * occ[v] > ans) ans = (ll)plen[v] * occ[v];
        occ[linkP[v]] += occ[v];
    }
    if (nodes == 2) ans = 0;
    cout << ans << "\n";
    return 0;
}
