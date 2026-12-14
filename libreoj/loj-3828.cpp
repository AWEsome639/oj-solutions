#include <bits/stdc++.h>
using namespace std;

int cls(int a, int b) {
    if (a == b) {
        if (a == 0) return 0;
        if (a == 1) return 1;
        return 2;
    }
    if (a > b) swap(a, b);
    if (a == 0 && b == 1) return 3;
    if (a == 0 && b == 2) return 4;
    return 5;
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    vector<int> eu(m), ev(m), ew(m), edgeClass(m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        scanf("%d%d%d", &eu[i], &ev[i], &ew[i]);
        adj[eu[i]].push_back(i);
        adj[ev[i]].push_back(i);
        edgeClass[i] = cls(0, 0);
    }
    vector<int> col(n + 1, 0); // 0 A, 1 B, 2 C
    // heap: (weight, edge)
    vector<priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>>> pq(6);
    for (int i = 0; i < m; i++) pq[0].push({ew[i], i});

    int q;
    scanf("%d", &q);
    char op[16];
    while (q--) {
        scanf("%s", op);
        if (op[0] == 'A' && op[1] == 's') { // AskXX
            int c;
            if (op[3] == 'A' && op[4] == 'A') c = 0;
            else if (op[3] == 'B' && op[4] == 'B') c = 1;
            else if (op[3] == 'C' && op[4] == 'C') c = 2;
            else if (op[3] == 'A' && op[4] == 'B') c = 3;
            else if (op[3] == 'A' && op[4] == 'C') c = 4;
            else c = 5;
            while (!pq[c].empty()) {
                auto top = pq[c].top();
                if (edgeClass[top.second] == c) break;
                pq[c].pop();
            }
            if (pq[c].empty()) printf("No Found!\n");
            else printf("%d\n", pq[c].top().first);
        } else {
            int x; scanf("%d", &x);
            int nc = (op[4] == 'A' ? 0 : op[4] == 'B' ? 1 : 2);
            if (col[x] == nc) continue;
            for (int e : adj[x]) {
                int oldC = edgeClass[e];
                edgeClass[e] = cls(eu[e] == x ? nc : col[eu[e]],
                                   ev[e] == x ? nc : col[ev[e]]);
                pq[edgeClass[e]].push({ew[e], e});
            }
            col[x] = nc;
        }
    }
    return 0;
}
// Time: O((m+sum deg) log m), Memory: O(m)
