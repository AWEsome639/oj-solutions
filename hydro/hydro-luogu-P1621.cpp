#include <bits/stdc++.h>
using namespace std;

int a, b, p;
vector<int> par;

int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}
void unite(int x, int y) {
    x = find(x); y = find(y);
    if (x != y) par[x] = y;
}

int main() {
    if (scanf("%d %d %d", &a, &b, &p) != 3) return 0;
    if (b < 1) return 0;
    par.resize(b + 1);
    for (int i = 0; i <= b; i++) par[i] = i;
    vector<char> comp(b + 1, 0);
    for (int q = 2; q <= b; q++) {
        if (comp[q]) continue;
        for (long long j = 1LL * q * q; j <= b; j += q) comp[(int)j] = 1;
        if (q < p) continue;
        int first = -1;
        long long start = ((long long)a + q - 1) / q * q;
        for (long long m = start; m <= b; m += q) {
            if (first < 0) first = (int)m;
            else unite(first, (int)m);
        }
    }
    int ans = 0;
    for (int i = a; i <= b; i++) if (find(i) == i) ans++;
    printf("%d\n", ans);
    return 0;
}
