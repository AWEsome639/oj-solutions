// BZOJ 1455 / Luogu P2713  Roman Game
// Leftist heap (mergeable heap) + disjoint set union.
// M i j : merge the two groups, ignore if either soldier is dead or same group.
// K i   : kill the soldier with the minimum score in i's group, print that
//         score; ignore (print 0) if i is already dead.
// Scores are pairwise distinct.  n <= 1e6, m <= 1e5, time limit 1000 ms.

#include <cstdio>
#include <algorithm>

using namespace std;

const int MAXN = 1000005;

int val[MAXN];    // score of each soldier
int lc[MAXN];     // left child
int rc[MAXN];     // right child
int dist[MAXN];   // null path length of the subtree (dist[0] = 0)
int uf[MAXN];     // DSU parent, find() returns the current heap root
char alive[MAXN];

// Merge two leftist heaps, return the new root.
int mergeHeap(int x, int y) {
    if (x == 0 || y == 0) return x | y;
    if (val[x] > val[y]) swap(x, y);
    rc[x] = mergeHeap(rc[x], y);
    if (dist[lc[x]] < dist[rc[x]]) swap(lc[x], rc[x]);
    dist[x] = dist[rc[x]] + 1;
    return x;
}

int findRoot(int x) {
    while (uf[x] != x) {
        uf[x] = uf[uf[x]];
        x = uf[x];
    }
    return x;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &val[i]) != 1) val[i] = 0;
        lc[i] = rc[i] = 0;
        dist[i] = 1;
        uf[i] = i;
        alive[i] = 1;
    }
    int m;
    if (scanf("%d", &m) != 1) return 0;
    for (int t = 0; t < m; t++) {
        char op[4];
        if (scanf("%1s", op) != 1) break;
        if (op[0] == 'M') {
            int i, j;
            scanf("%d%d", &i, &j);
            if (!alive[i] || !alive[j]) continue;
            int a = findRoot(i);
            int b = findRoot(j);
            if (a == b) continue;
            int r = mergeHeap(a, b);
            uf[r] = r;
            uf[a == r ? b : a] = r;
        } else {
            int i;
            scanf("%d", &i);
            if (!alive[i]) {
                printf("0\n");
                continue;
            }
            int r = findRoot(i);
            printf("%d\n", val[r]);
            alive[r] = 0;
            int nr = mergeHeap(lc[r], rc[r]);
            lc[r] = rc[r] = 0;
            dist[r] = 1;
            if (nr) {
                uf[nr] = nr;
                uf[r] = nr;
            } else {
                uf[r] = r;
            }
        }
    }
    return 0;
}
