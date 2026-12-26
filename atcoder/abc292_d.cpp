#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<int> parent(N + 1), sz(N + 1), edges(N + 1);
    for (int i = 1; i <= N; i++) {
        parent[i] = i;
        sz[i] = 1;
        edges[i] = 0;
    }
    function<int(int)> find = [&](int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        int ru = find(u), rv = find(v);
        if (ru != rv) {
            if (sz[ru] < sz[rv]) swap(ru, rv);
            parent[rv] = ru;
            sz[ru] += sz[rv];
            edges[ru] += edges[rv];
        }
        edges[ru]++;
    }
    for (int i = 1; i <= N; i++) {
        if (find(i) == i) {
            if (sz[i] != edges[i]) {
                printf("No\n");
                return 0;
            }
        }
    }
    printf("Yes\n");
    return 0;
}
