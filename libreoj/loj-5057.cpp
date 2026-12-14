#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;

int n, m;
vector<int> adj[MAXN];
bool struck[MAXN];

int main() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int nonStuck = n;
    int goodEdges = n - 1;
    scanf("%d", &m);
    while (m--) {
        int z;
        scanf("%d", &z);
        if (z > 0) {
            int v = z;
            struck[v] = true;
            nonStuck--;
            for (int u : adj[v]) {
                if (!struck[u]) goodEdges--;
            }
        } else {
            int v = -z;
            struck[v] = false;
            nonStuck++;
            for (int u : adj[v]) {
                if (!struck[u]) goodEdges++;
            }
        }
        int comp = (nonStuck == 0) ? 0 : nonStuck - goodEdges;
        printf("%d\n", comp);
    }
    return 0;
}
// Time: O(n + m), Memory: O(n)
