#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;

int n, m, Q;
int key[MAXN]; // key[x] = room holding key for door x (0 means unlocked)
int head[MAXN], nxt[MAXN], to[MAXN], eNum;
int deg[MAXN];
int ord[MAXN], ordCnt;
int L[MAXN], R[MAXN];

void addEdge(int from, int t) {
    to[++eNum] = t;
    nxt[eNum] = head[from];
    head[from] = eNum;
    deg[t]++;
}

void topoSort() {
    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (deg[i] == 0) q.push(i);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        ord[++ordCnt] = x;
        for (int i = head[x]; i; i = nxt[i])
            if (--deg[to[i]] == 0) q.push(to[i]);
    }
}

void calc(int x) {
    int l = x, r = x;
    while (true) {
        int pl = l, pr = r;
        while (l > 1 && (!key[l - 1] || (l <= key[l - 1] && key[l - 1] <= r)))
            l = L[l - 1];
        while (r < n && (!key[r] || (l <= key[r] && key[r] <= r)))
            r = R[r + 1];
        if (pl == l && pr == r) break;
    }
    L[x] = l;
    R[x] = r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> Q;
    for (int i = 1; i <= m; i++) {
        int x, y;
        cin >> x >> y;
        key[x] = y;
        if (y <= x) addEdge(x + 1, x);
        else addEdge(x, x + 1);
    }

    topoSort();

    for (int i = 1; i <= n; i++) L[i] = R[i] = i;
    for (int i = 1; i <= n; i++) calc(ord[i]);

    string out;
    for (int i = 0; i < Q; i++) {
        int s, t;
        cin >> s >> t;
        out += (L[s] <= t && t <= R[s]) ? "YES\n" : "NO\n";
    }
    cout << out;
    return 0;
}
