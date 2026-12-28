#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, amount, years, d;
    if (!(cin >> T)) return 0;
    while (T--) {
        cin >> amount >> years;
        cin >> d;
        vector<pair<int,int>> bonds(d);
        int maxV = 0;
        for (int i = 0; i < d; i++) {
            int v, r; cin >> v >> r;
            bonds[i] = {v / 1000, r};
            maxV = max(maxV, v / 1000);
        }
        // upper bound on scaled capital
        int MAXU = 50005;
        // actual bound based on 10% annual max
        {
            double ub = (double)amount * pow(1.1, years + 1) / 1000.0 + 100;
            if (ub < 100) ub = 100;
            MAXU = (int)min(60000.0, ub + 10);
        }
        vector<int> f(MAXU + 1, 0);
        for (int w = 1; w <= MAXU; w++) {
            int best = f[w - 1];
            for (auto &b : bonds) {
                if (b.first <= w) {
                    int cand = f[w - b.first] + b.second;
                    if (cand > best) best = cand;
                }
            }
            f[w] = best;
        }
        long long capital = amount;
        for (int y = 0; y < years; y++) {
            int units = (int)(capital / 1000);
            if (units > MAXU) units = MAXU;
            capital += f[units];
        }
        cout << capital << '\n';
    }
    return 0;
}
