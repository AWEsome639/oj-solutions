#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Tc;
    cin >> Tc;
    while (Tc--) {
        int Vmax, N;
        cin >> Vmax >> N;
        int cap = Vmax / 10;
        vector<int> V(N+1), C(N+1), U(N+1), W(N+1);
        for (int i = 1; i <= N; ++i) {
            cin >> V[i] >> C[i] >> U[i];
            W[i] = V[i] * C[i];
            V[i] /= 10;
        }
        vector<vector<int>> main_items;
        vector<int> main_id(N+1, -1);
        vector<vector<int>> attach(N+1);
        for (int i = 1; i <= N; ++i) {
            if (U[i] == 0) {
                main_id[i] = (int)main_items.size();
                main_items.push_back({i});
            } else {
                attach[U[i]].push_back(i);
            }
        }
        vector<int> dp(cap+1, 0);
        for (int g = 0; g < (int)main_items.size(); ++g) {
            int m = main_items[g][0];
            vector<pair<int,int>> combos;
            int v0 = V[m], w0 = W[m];
            combos.push_back({v0, w0});
            vector<int> att = attach[m];
            int sz = (int)att.size();
            if (sz >= 1) {
                int v1 = V[att[0]], w1 = W[att[0]];
                combos.push_back({v0+v1, w0+w1});
            }
            if (sz >= 2) {
                int v1 = V[att[0]], w1 = W[att[0]];
                int v2 = V[att[1]], w2 = W[att[1]];
                combos.push_back({v0+v1+v2, w0+w1+w2});
                combos.push_back({v0+v2, w0+w2});
            }
            for (int c = cap; c >= 0; --c) {
                for (auto &p : combos) {
                    int vol = p.first, val = p.second;
                    if (c >= vol) {
                        dp[c] = max(dp[c], dp[c-vol] + val);
                    }
                }
            }
        }
        cout << dp[cap] << "\n";
    }
    return 0;
}
