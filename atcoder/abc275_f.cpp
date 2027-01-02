#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
int main(){
    int N, M;
    scanf("%d %d", &N, &M);
    vector<int> a(N);
    for (int i = 0; i < N; i++) scanf("%d", &a[i]);
    vector<int> f(M + 1, INF), g(M + 1, INF);
    f[0] = 0;
    g[0] = 1;
    for (int i = 0; i < N; i++) {
        vector<int> nf(M + 1, INF), ng(M + 1, INF);
        for (int s = 0; s <= M; s++) {
            if (f[s] < INF) {
                if (s + a[i] <= M && f[s] < nf[s + a[i]]) nf[s + a[i]] = f[s];
                if (f[s] + 1 < ng[s]) ng[s] = f[s] + 1;
            }
            if (g[s] < INF) {
                if (g[s] < ng[s]) ng[s] = g[s];
                if (s + a[i] <= M && g[s] < nf[s + a[i]]) nf[s + a[i]] = g[s];
            }
        }
        f.swap(nf);
        g.swap(ng);
    }
    for (int k = 1; k <= M; k++) {
        int v = min(f[k], g[k]);
        printf("%d\n", v >= INF ? -1 : v);
    }
    return 0;
}
