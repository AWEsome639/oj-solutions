#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double Td;
    int N;
    while (cin >> Td >> N) {
        vector<long long> w(N);
        for (int i = 0; i < N; ++i) cin >> w[i];

        // Candidate upper bound v = w[i]/k.
        set<double> cands;
        const int K = 50;
        for (int i = 0; i < N; ++i)
            for (int k = 1; k <= K; ++k)
                cands.insert((double)w[i] / k);

        int best = INT_MAX;
        for (double v : cands) {
            if (v <= 0) continue;
            int cuts = 0;
            double lo = 1e100, hi = 0;
            for (int j = 0; j < N; ++j) {
                int kj = (int)ceil((double)w[j] / v);
                if (kj < 1) kj = 1;
                double b = (double)w[j] / kj;
                cuts += kj - 1;
                if (b < lo) lo = b;
                if (b > hi) hi = b;
            }
            if (hi > 0 && lo / hi > Td + 1e-9)
                best = min(best, cuts);
        }
        cout << best << "\n";
    }
    return 0;
}
