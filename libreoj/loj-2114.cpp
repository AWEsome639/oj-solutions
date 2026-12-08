#include <cstdio>
#include <vector>
#include <queue>
using namespace std;

int main(){
    int D;
    if (scanf("%d", &D) != 1) return 0;
    while (D--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<vector<int> > rev(n + 1);
        vector<int> outdeg(n + 1, 0);
        for (int i = 0; i < m; i++) {
            int x, y;
            scanf("%d %d", &x, &y);   /* x must be cooked before y */
            rev[y].push_back(x);      /* reversed edge y -> x */
            outdeg[x]++;
        }
        /* topological sort on the reversed graph, always take the largest label */
        priority_queue<int> pq;
        for (int i = 1; i <= n; i++) if (outdeg[i] == 0) pq.push(i);
        vector<int> order;
        order.reserve(n);
        while (!pq.empty()) {
            int u = pq.top(); pq.pop();
            order.push_back(u);
            for (size_t k = 0; k < rev[u].size(); k++) {
                int v = rev[u][k];
                if (--outdeg[v] == 0) pq.push(v);
            }
        }
        if ((int)order.size() < n) { printf("Impossible!\n"); continue; }
        for (int i = n - 1; i >= 0; i--) {
            printf("%d", order[i]);
            if (i == 0) printf("\n"); else printf(" ");
        }
    }
    return 0;
}
