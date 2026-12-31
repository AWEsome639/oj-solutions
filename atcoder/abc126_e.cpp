#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    explicit DSU(int n) : p(n) { for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) p[a] = b; }
};

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    DSU d(N);
    for (int i = 0; i < M; i++) {
        int x, y, z;
        scanf("%d %d %d", &x, &y, &z);
        d.unite(x - 1, y - 1);
    }
    int ans = 0;
    for (int i = 0; i < N; i++) if (d.find(i) == i) ans++;
    printf("%d\n", ans);
    return 0;
}
