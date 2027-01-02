#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long X, Y;
    scanf("%d %lld %lld", &n, &X, &Y);
    vector<int> P(n); vector<long long> T(n);
    for (int i = 1; i <= n - 1; i++) scanf("%d %lld", &P[i], &T[i]);
    const int M = 840;
    vector<long long> h(M, Y), nh(M);
    for (int i = n - 1; i >= 1; i--) {
        int p = P[i]; long long t = T[i];
        for (int r = 0; r < M; r++) {
            int w = (p - r % p) % p;
            long long nt = (long long)w + t;
            nh[r] = nt + h[(int)((r + nt) % M)];
        }
        h.swap(nh);
    }
    int q; scanf("%d", &q);
    while (q--) {
        long long qi; scanf("%lld", &qi);
        long long t = qi + X;
        printf("%lld\n", t + h[(int)(t % M)]);
    }
    return 0;
}
