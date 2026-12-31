#include <bits/stdc++.h>
using namespace std;
int N, M; long long K;
struct E { int u, v; long long w; };
vector<E> es;
long long best = LLONG_MAX;
int par[10];
int find(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
int pick[10];
void rec(int idx, int cnt) {
    if (cnt == N - 1) {
        for (int i = 1; i <= N; i++) par[i] = i;
        long long sum = 0;
        for (int i = 0; i < N - 1; i++) {
            int a = find(es[pick[i]].u), b = find(es[pick[i]].v);
            if (a == b) return;
            par[a] = b;
            sum += es[pick[i]].w;
        }
        long long c = sum % K;
        if (c < best) best = c;
        return;
    }
    if (idx >= M || M - idx < N - 1 - cnt) return;
    pick[cnt] = idx;
    rec(idx + 1, cnt + 1);
    rec(idx + 1, cnt);
}
int main() {
    scanf("%d %d %lld", &N, &M, &K);
    es.resize(M);
    for (int i = 0; i < M; i++) scanf("%d %d %lld", &es[i].u, &es[i].v, &es[i].w);
    rec(0, 0);
    printf("%lld\n", best % K);
    return 0;
}
