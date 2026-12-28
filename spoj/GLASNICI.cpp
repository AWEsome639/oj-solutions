#include <bits/stdc++.h>
using namespace std;

bool feasible(const vector<double>& D, int N, double K, double T) {
    double c = D[0];
    for (int i = 1; i < N; ++i) {
        double gap = D[i] - c - K;
        if (gap > 0) {
            double t = gap / 2.0;
            if (t > T + 1e-12) return false;
            c = D[i] - 2.0 * t;
        } else {
            if (D[i] > c) c = D[i];
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cout << fixed << setprecision(3);

    while (T--) {
        double K;
        int N;
        cin >> K >> N;
        vector<double> D(N);
        for (int i = 0; i < N; ++i) {
            cin >> D[i];
        }

        double lo = 0.0, hi = 1e9;
        for (int iter = 0; iter < 70; ++iter) {
            double mid = (lo + hi) / 2.0;
            if (feasible(D, N, K, mid)) {
                hi = mid;
            } else {
                lo = mid;
            }
        }

        cout << hi << "\n";
    }

    return 0;
}
