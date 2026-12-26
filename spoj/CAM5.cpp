#include <bits/stdc++.h>
using namespace std;

static int par[100005];
int findr(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n, e;
        scanf("%d", &n);
        scanf("%d", &e);
        for (int i = 0; i < n; i++) par[i] = i;
        int comps = n;
        for (int i = 0; i < e; i++) {
            int a, b;
            scanf("%d %d", &a, &b);
            int ra = findr(a), rb = findr(b);
            if (ra != rb) { par[ra] = rb; comps--; }
        }
        printf("%d\n", comps);
    }
    return 0;
}
