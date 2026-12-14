#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2005;
int N, M;
vector<int> chJ[MAXN], chI[MAXN];
int parJ[MAXN], parI[MAXN];
long long G[MAXN][MAXN];

int main() {
    scanf("%d %d", &N, &M);
    int rootJ = 0, rootI = 0;
    for (int a = 1; a <= N; a++) {
        int p, q;
        scanf("%d %d", &p, &q);
        parJ[a] = p; parI[a] = q;
        if (p == 0) rootJ = a; else chJ[p].push_back(a);
        if (q == 0) rootI = a; else chI[q].push_back(a);
    }
    for (int b = 1; b <= M; b++) {
        int r, s;
        scanf("%d %d", &r, &s);
        G[r][s]++;
    }
    queue<int> q;
    q.push(rootJ);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u != rootJ) {
            for (int s = 1; s <= N; s++) G[u][s] += G[parJ[u]][s];
        }
        for (int v : chJ[u]) q.push(v);
    }
    for (int a = 1; a <= N; a++) {
        long long ans = 0;
        int u = a;
        while (u != 0) {
            ans += G[a][u];
            u = parI[u];
        }
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(N^2 + M), Memory: O(N^2)
