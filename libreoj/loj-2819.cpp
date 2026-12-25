#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) {
        char buf[2005];
        scanf("%s", buf);
        g[i] = buf;
    }
    // below[j] = maximum triangle height with apex at column j of the row below.
    // Out-of-grid neighbours contribute height 0.
    vector<int> below(N, 0), cur(N, 0);
    long long ans = 0;
    for (int i = N - 1; i >= 0; i--) {
        for (int j = 0; j < N; j++) {
            if (g[i][j] == '#') {
                int downLeft  = (j > 0 ? below[j - 1] : 0);
                int downMid   = below[j];
                int downRight = (j + 1 < N ? below[j + 1] : 0);
                cur[j] = 1 + min(downLeft, min(downMid, downRight));
                ans += cur[j];
            } else {
                cur[j] = 0;
            }
        }
        swap(below, cur);
    }
    printf("%lld\n", ans);
    return 0;
}
