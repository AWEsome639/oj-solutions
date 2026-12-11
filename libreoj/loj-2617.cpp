#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

int n, m;
vector<int> g[1005];
int col[1005];
int seatOf[1005];
bool seen[1005];

bool augment(int u) {
    for (size_t t = 0; t < g[u].size(); ++t) {
        int v = g[u][t];
        if (seen[v]) continue;
        seen[v] = true;
        if (seatOf[v] == -1 || augment(seatOf[v])) {
            seatOf[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    memset(col, -1, sizeof(col));
    for (int s = 0; s < n; ++s) {
        if (col[s] != -1) continue;
        int q[1005], head = 0, tail = 0;
        col[s] = 0;
        q[tail++] = s;
        while (head < tail) {
            int u = q[head++];
            for (size_t t = 0; t < g[u].size(); ++t) {
                int v = g[u][t];
                if (col[v] == -1) { col[v] = col[u] ^ 1; q[tail++] = v; }
            }
        }
    }
    for (int v = 0; v < n; ++v) seatOf[v] = -1;
    int paired = 0;
    for (int u = 0; u < n; ++u) {
        if (col[u] != 0) continue;
        memset(seen, 0, sizeof(seen));
        if (augment(u)) ++paired;
    }
    printf("%d\n", n - paired);
    return 0;
}
