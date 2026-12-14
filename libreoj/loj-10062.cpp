#include <bits/stdc++.h>
using namespace std;

const int MAXN = 30005;
int ch[MAXN][2], fail[MAXN], tot = 1;
bool bad[MAXN];

void insert(const string &s) {
    int u = 1;
    for (char c : s) {
        int b = c - '0';
        if (!ch[u][b]) ch[u][b] = ++tot;
        u = ch[u][b];
    }
    bad[u] = true;
}

void build() {
    queue<int> q;
    fail[1] = 1;
    for (int b = 0; b < 2; b++) {
        if (ch[1][b]) { fail[ch[1][b]] = 1; q.push(ch[1][b]); }
        else ch[1][b] = 1;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        bad[u] = bad[u] || bad[fail[u]];
        for (int b = 0; b < 2; b++) {
            int v = ch[u][b];
            if (v) { fail[v] = ch[fail[u]][b]; q.push(v); }
            else ch[u][b] = ch[fail[u]][b];
        }
    }
}

int vis[MAXN]; // 0 unvisited, 1 in stack, 2 done
bool dfs(int u) {
    vis[u] = 1;
    for (int b = 0; b < 2; b++) {
        int v = ch[u][b];
        if (bad[v]) continue;
        if (vis[v] == 1) return true;
        if (vis[v] == 0 && dfs(v)) return true;
    }
    vis[u] = 2;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s);
    }
    build();
    if (dfs(1)) cout << "TAK\n";
    else cout << "NIE\n";
    return 0;
}
