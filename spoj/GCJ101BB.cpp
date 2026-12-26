#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int C;
    if (scanf("%d", &C) != 1) return 0;
    string out;
    for (int tc = 1; tc <= C; tc++) {
        int N, K;
        ll B, T;
        scanf("%d %d %lld %lld", &N, &K, &B, &T);
        vector<ll> X(N), V(N);
        for (int i = 0; i < N; i++) scanf("%lld", &X[i]);
        for (int i = 0; i < N; i++) scanf("%lld", &V[i]);
        out += "Case #";
        out += to_string(tc);
        out += ": ";
        if (K == 0) {
            out += "0\n";
            continue;
        }
        int badAfter = 0;
        int goodCount = 0;
        ll swaps = 0;
        for (int i = N - 1; i >= 0; i--) {
            if (B - X[i] <= V[i] * T) {
                goodCount++;
                swaps += badAfter;
                if (goodCount == K) break;
            } else {
                badAfter++;
            }
        }
        if (goodCount < K) out += "IMPOSSIBLE\n";
        else {
            out += to_string(swaps);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
