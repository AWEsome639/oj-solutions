#include <bits/stdc++.h>
using namespace std;

// ASCII comment: Precompute binomial coefficients up to 100

const int MAXN = 100;
double C[MAXN+1][MAXN+1];

void precompute_binom() {
    for (int n = 0; n <= MAXN; ++n) {
        C[n][0] = 1.0;
        for (int k = 1; k <= n; ++k) {
            C[n][k] = C[n-1][k-1] + C[n-1][k];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    precompute_binom();

    int T;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;
        double ans = 0.0;
        if (K == 2) {
            // Even K=2, median is (N+1)/2
            ans = (N + 1) / 2.0;
        } else {
            // Odd K=2m+1
            int m = (K - 1) / 2;
            double denom = C[N][K];
            double num = 0.0;
            for (int r = 1; r <= N; ++r) {
                // C(r-1, m) * C(N-r, m)
                if (r-1 >= m && N-r >= m) {
                    double ways = C[r-1][m] * C[N-r][m];
                    num += r * ways;
                }
            }
            ans = num / denom;
        }
        cout << fixed << setprecision(7) << ans << '\n';
    }
    return 0;
}
