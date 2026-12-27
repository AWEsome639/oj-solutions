#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    int caseNo = 1;
    const long double PI = acosl(-1.0L);

    while (cin >> N && N != 0) {
        vector<long double> samples(N);
        for (int i = 0; i < N; ++i) {
            cin >> samples[i];
        }

        // Precompute v[f][k] for f = 400..600, k = 0..N-1
        // v[f][k] = sin( f * (k+1) / N * PI / 180 )
        vector<vector<long double>> v(601, vector<long double>(N));
        for (int f = 400; f <= 600; ++f) {
            for (int k = 0; k < N; ++k) {
                long double angle = (long double)f * (k + 1) / N * PI / 180.0L;
                v[f][k] = sinl(angle);
            }
        }

        long double bestSSE = numeric_limits<long double>::max();
        int best1 = 400, best2 = 401;

        for (int f1 = 400; f1 <= 600; ++f1) {
            for (int f2 = f1 + 1; f2 <= 600; ++f2) {
                long double sse = 0.0L;
                for (int k = 0; k < N; ++k) {
                    long double diff = samples[k] - v[f1][k] - v[f2][k];
                    sse += diff * diff;
                }
                if (sse < bestSSE) {
                    bestSSE = sse;
                    best1 = f1;
                    best2 = f2;
                }
            }
        }

        cout << "Case " << caseNo << ", f1 = " << best1 << ", f2 = " << best2 << "\n";
        ++caseNo;
    }

    return 0;
}
