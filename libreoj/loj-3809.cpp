#include <bits/stdc++.h>
using namespace std;

int A, B, m;
vector<int> a, b;
vector<vector<char>> fr;
vector<int> oddB, evenB;
vector<vector<int>> adj;

int popcnt(int x) {
    int r = 0;
    while (x) { x -= x & -x; ++r; }
    return r;
}

int matchR[3005];
int vis[3005], tag;

bool dfs(int u, vector<char>& inC) {
    for (int v : adj[u]) {
        int y = evenB[v];
        if (!inC[y] || vis[v] == tag) continue;
        vis[v] = tag;
        if (matchR[v] == -1 || dfs(matchR[v], inC)) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int solve(const vector<int>& S) {
    vector<char> inC(B + 1, 1);
    for (int i : S)
        for (int j = 1; j <= B; ++j)
            if (!fr[i][j]) inC[j] = 0;
    int c = 0;
    for (int j = 1; j <= B; ++j) c += inC[j];
    memset(matchR, -1, sizeof(matchR));
    int mat = 0;
    for (int u = 0; u < (int)oddB.size(); ++u) {
        ++tag;
        if (dfs(u, inC)) ++mat;
    }
    return (int)S.size() + c - mat;
}

int main() {
    scanf("%d %d %d", &A, &B, &m);
    a.resize(A + 1);
    b.resize(B + 1);
    fr.assign(A + 1, vector<char>(B + 1, 0));
    for (int i = 1; i <= A; ++i) scanf("%d", &a[i]);
    for (int i = 1; i <= B; ++i) scanf("%d", &b[i]);
    for (int i = 1; i <= m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        fr[x][y] = 1;
    }

    for (int i = 1; i <= B; ++i) {
        if (b[i] & 1) oddB.push_back(i);
        else evenB.push_back(i);
    }
    adj.resize(oddB.size());
    for (int i = 0; i < (int)oddB.size(); ++i) {
        int x = oddB[i];
        for (int j = 0; j < (int)evenB.size(); ++j) {
            int y = evenB[j];
            if ((popcnt(b[x] | b[y]) & 1) == 0) adj[i].push_back(j);
        }
    }

    int ans = solve({});
    for (int i = 1; i <= A; ++i) {
        vector<int> S; S.push_back(i);
        ans = max(ans, solve(S));
    }
    for (int i = 1; i <= A; ++i)
        for (int j = i + 1; j <= A; ++j)
            if ((a[i] & 1) != (a[j] & 1)) {
                vector<int> S; S.push_back(i); S.push_back(j);
                ans = max(ans, solve(S));
            }

    printf("%d\n", ans);
    return 0;
}
// Time: O(A^2 * B * E), Memory: O(A*B + B^2)
