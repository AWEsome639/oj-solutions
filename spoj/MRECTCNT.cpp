#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Precompute phi up to N+1
    vector<int> phi(N + 2);
    for (int i = 0; i <= N + 1; ++i) phi[i] = i;
    for (int i = 2; i <= N + 1; ++i) {
        if (phi[i] == i) { // prime
            for (int j = i; j <= N + 1; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }

    long long ans = 0;

    // Iterate over divisors of N
    for (int d = 1; (long long)d * d <= N; ++d) {
        if (N % d == 0) {
            int g1 = d;
            int g2 = N / d;

            // handle g1
            int S1 = N / g1 + 1;
            if (S1 == 2) {
                ans += 1;
            } else if (S1 >= 3) {
                ans += phi[S1] / 2;
            }

            // handle g2 if different
            if (g2 != g1) {
                int S2 = N / g2 + 1;
                if (S2 == 2) {
                    ans += 1;
                } else if (S2 >= 3) {
                    ans += phi[S2] / 2;
                }
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
