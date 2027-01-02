#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> A(N), B(N);
    int total = 0;
    for (int i = 0; i < N; i++) {
        scanf("%d %d", &A[i], &B[i]);
        total += B[i];
    }
    if (total % 3 != 0) { printf("-1\n"); return 0; }
    int T = total / 3;
    const int INF = 1000000000;
    int W = T + 1;
    vector<int> dp(W * W, INF), nd(W * W, INF);
    dp[0] = 0;
    for (int i = 0; i < N; i++) {
        int a = A[i], b = B[i];
        nd.assign(W * W, INF);
        int c3 = (a == 3) ? 0 : 1;
        int c1 = (a == 1) ? 0 : 1;
        int c2 = (a == 2) ? 0 : 1;
        for (int s1 = 0; s1 <= T; s1++) {
            int base = s1 * W;
            for (int s2 = 0; s2 <= T; s2++) {
                int cur = dp[base + s2];
                if (cur >= INF) continue;
                int v = cur + c3;
                if (v < nd[base + s2]) nd[base + s2] = v;
                if (s1 + b <= T) {
                    int nxt = (s1 + b) * W + s2;
                    int nv = cur + c1;
                    if (nv < nd[nxt]) nd[nxt] = nv;
                }
                if (s2 + b <= T) {
                    int nxt = base + s2 + b;
                    int nv = cur + c2;
                    if (nv < nd[nxt]) nd[nxt] = nv;
                }
            }
        }
        dp.swap(nd);
    }
    int ans = dp[T * W + T];
    printf("%d\n", ans >= INF ? -1 : ans);
    return 0;
}
