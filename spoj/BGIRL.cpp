#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int par[MAXN], sz[MAXN];
bool isPrime[MAXN];

int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (sz[a] < sz[b]) swap(a, b);
    par[b] = a; sz[a] += sz[b];
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        for (int i = 1; i <= N; i++) { par[i] = i; sz[i] = 1; }
        fill(isPrime, isPrime + N + 1, true);
        if (N >= 0) isPrime[0] = false;
        if (N >= 1) isPrime[1] = false;
        for (int i = 2; i * i <= N; i++)
            if (isPrime[i])
                for (int j = i * i; j <= N; j += i) isPrime[j] = false;
        for (int k = 0; k < M; k++) {
            int a, b; scanf("%d %d", &a, &b);
            unite(a, b);
        }
        int ans = -1;
        for (int i = 1; i <= N; i++)
            if (par[i] == i && isPrime[sz[i]]) ans = max(ans, sz[i]);
        printf("%d\n", ans);
    }
    return 0;
}
