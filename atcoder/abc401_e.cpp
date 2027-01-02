#include <bits/stdc++.h>
using namespace std;

static int par[200005];
static int sz_[200005];
int fnd(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 1; i <= N; i++) { par[i] = i; sz_[i] = 1; }
    vector<int> cnt(N + 1, 0);   /* neighbors already inside prefix */
    int comp = 0;                 /* components among vertices 1..k */
    int over = 0;                 /* vertices > k having a neighbor <= k */
    for (int k = 1; k <= N; k++) {
        /* vertex k stops being "outside" */
        if (cnt[k] >= 1) over--;
        comp++;
        for (int v : adj[k]) {
            if (v > k) {
                cnt[v]++;
                if (cnt[v] == 1) over++;
            } else {
                int a = fnd(k), b = fnd(v);
                if (a != b) { par[a] = b; comp--; }
            }
        }
        if (comp == 1) printf("%d\n", over);
        else printf("-1\n");
    }
    return 0;
}
