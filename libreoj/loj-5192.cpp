#include <bits/stdc++.h>
using namespace std;

int N;
vector<int> P;

void build(int l, int len, int off) {
    if (len == 2) {
        P[l] = off + 1;
        P[l + 1] = off;
        return;
    }
    int h = len / 2;
    // after exchange, old lower half occupies first h destinations
    build(l, h, off + h);
    build(l + h, h, off);
}

int main() {
    int n;
    long long t;
    scanf("%d %lld", &n, &t);
    N = 1 << n;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) scanf("%lld", &a[i]);
    P.assign(N, 0);
    build(0, N, 0);
    // P^t[i]: out[i] = src[P[i]], repeated t times
    vector<int> ans(N, 0);
    vector<int> vis(N, 0);
    for (int i = 0; i < N; i++) {
        if (vis[i]) continue;
        vector<int> cyc;
        int cur = i;
        while (!vis[cur]) { vis[cur] = 1; cyc.push_back(cur); cur = P[cur]; }
        int L = (int)cyc.size();
        long long shift = t % L;
        for (int k = 0; k < L; k++) {
            int src = cyc[(k + shift) % L];
            ans[cyc[k]] = (int)a[src];
        }
    }
    for (int i = 0; i < N; i++) printf("%d%c", ans[i], i + 1 == N ? '\n' : ' ');
    return 0;
}
// Time: O(2^n), Memory: O(2^n)
