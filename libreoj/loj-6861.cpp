#include <bits/stdc++.h>
using namespace std;

const int MAXID = 100005;

struct Node {
    char type;
    int a, b, c;
};

int main() {
    long long m;
    int n, q;
    scanf("%lld %d %d", &m, &n, &q);

    vector<Node> nodes(n);
    vector<int> owner(MAXID, -1);
    vector<vector<int>> consumers(MAXID);

    for (int i = 0; i < n; i++) {
        char t[2];
        int a, b, c;
        scanf("%s %d %d %d", t, &a, &b, &c);
        nodes[i].type = t[0];
        nodes[i].a = a; nodes[i].b = b; nodes[i].c = c;
        if (t[0] == 'S') {
            owner[b] = i; owner[c] = i;
            consumers[a].push_back(i);
        } else {
            owner[c] = i;
            consumers[a].push_back(i);
            consumers[b].push_back(i);
        }
    }

    vector<long long> len(MAXID, 0);
    vector<int> indeg(n, 0);
    // count distinct inputs per node
    for (int i = 0; i < n; i++) {
        if (nodes[i].type == 'S') indeg[i] = 1;
        else indeg[i] = 2;
    }
    vector<bool> vis(MAXID, false);
    queue<int> qu;
    len[1] = m;
    vis[1] = true;
    qu.push(1);
    while (!qu.empty()) {
        int id = qu.front(); qu.pop();
        for (int ni : consumers[id]) {
            indeg[ni]--;
            if (indeg[ni] > 0) continue;
            Node &nd = nodes[ni];
            if (nd.type == 'S') {
                len[nd.b] = (len[nd.a] + 1) / 2;
                len[nd.c] = len[nd.a] / 2;
                if (!vis[nd.b]) { vis[nd.b] = true; qu.push(nd.b); }
                if (!vis[nd.c]) { vis[nd.c] = true; qu.push(nd.c); }
            } else {
                len[nd.c] = len[nd.a] + len[nd.b];
                if (!vis[nd.c]) { vis[nd.c] = true; qu.push(nd.c); }
            }
        }
    }

    while (q--) {
        int x; long long k;
        scanf("%d %lld", &x, &k);
        if (k > len[x]) { printf("none\n"); continue; }
        int cur = x;
        long long pos = k;
        while (cur != 1) {
            int ni = owner[cur];
            Node &nd = nodes[ni];
            if (nd.type == 'S') {
                if (cur == nd.b) { pos = 2 * pos - 1; cur = nd.a; }
                else { pos = 2 * pos; cur = nd.a; }
            } else {
                long long L1 = len[nd.a], L2 = len[nd.b];
                long long mixed = 2 * min(L1, L2);
                if (pos <= mixed) {
                    if (pos % 2 == 1) { pos = (pos + 1) / 2; cur = nd.a; }
                    else { pos = pos / 2; cur = nd.b; }
                } else if (L1 > L2) {
                    pos = pos - L2; cur = nd.a;
                } else {
                    pos = pos - L1; cur = nd.b;
                }
            }
        }
        printf("%lld\n", pos);
    }
    return 0;
}
// Time: O(n + q * depth), Memory: O(n + MAXID)
