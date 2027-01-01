#include <bits/stdc++.h>
using namespace std;
int par[200005];
int find(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    for (int i = 0; i <= N; i++) par[i] = i;
    for (int i = 0; i < Q; i++) {
        int l, r;
        scanf("%d %d", &l, &r);
        int a = find(l - 1), b = find(r);
        if (a != b) par[a] = b;
    }
    printf("%s\n", find(0) == find(N) ? "Yes" : "No");
    return 0;
}
