#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int K, M;
        scanf("%d %d", &K, &M);
        vector<int> dp(K + 1, 0);
        for (int i = 0; i < M; ++i) {
            int A, B;
            scanf("%d %d", &A, &B);
            for (int w = K; w >= A; --w) {
                int cand = dp[w - A] + B;
                if (cand > dp[w]) dp[w] = cand;
            }
        }
        out += "Hey stupid robber, you can get " + to_string(dp[K]) + ".\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
