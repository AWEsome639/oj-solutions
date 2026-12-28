#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int K, N, M;
    while (cin >> K >> N >> M) {
        if (K == 0 && N == 0 && M == 0) break;
        
        vector<int> c(N), v(N);
        for (int i = 0; i < N; ++i) {
            cin >> c[i] >> v[i];
        }
        
        const int NEG = -1e9;
        const int MAXC = M;
        const int MAXD = K;
        const int MAXN = N;
        
        // dp[day][last][cost] = max doubled benefit
        // last = N means imaginary dish before day 1
        vector<vector<vector<int>>> dp(MAXD+1, vector<vector<int>>(MAXN+1, vector<int>(MAXC+1, NEG)));
        dp[0][N][0] = 0;
        
        // parent[day][last][cost] = {prevDay, prevLast, prevCost, type}
        // type 0: from dp[i-1][j][c-cj] (same dish continue)
        // type 1: from dp[i-1][m][c-cj] + 2vj (different dish)
        // type 2: from dp[i-2][m][c-2cj] + 3vj (two same after different)
        vector<vector<vector<tuple<int,int,int,int>>>> parent(
            MAXD+1, vector<vector<tuple<int,int,int,int>>>(
                MAXN+1, vector<tuple<int,int,int,int>>(MAXC+1, make_tuple(-1,-1,-1,-1))));
        
        for (int i = 1; i <= K; ++i) {
            for (int j = 0; j < N; ++j) {
                int cj = c[j];
                int vj = v[j];
                for (int cost = 0; cost <= M; ++cost) {
                    // same dish continue
                    if (cost >= cj && dp[i-1][j][cost-cj] != NEG) {
                        int val = dp[i-1][j][cost-cj];
                        if (val > dp[i][j][cost]) {
                            dp[i][j][cost] = val;
                            parent[i][j][cost] = make_tuple(i-1, j, cost-cj, 0);
                        }
                    }
                    // different dish
                    for (int m = 0; m <= N; ++m) {
                        if (m == j) continue;
                        if (cost >= cj && dp[i-1][m][cost-cj] != NEG) {
                            int val = dp[i-1][m][cost-cj] + 2*vj;
                            if (val > dp[i][j][cost]) {
                                dp[i][j][cost] = val;
                                parent[i][j][cost] = make_tuple(i-1, m, cost-cj, 1);
                            }
                        }
                        // two same after different
                        if (i >= 2 && cost >= 2*cj && dp[i-2][m][cost-2*cj] != NEG) {
                            int val = dp[i-2][m][cost-2*cj] + 3*vj;
                            if (val > dp[i][j][cost]) {
                                dp[i][j][cost] = val;
                                parent[i][j][cost] = make_tuple(i-2, m, cost-2*cj, 2);
                            }
                        }
                    }
                }
            }
        }
        
        int bestBenefit = NEG;
        int bestCost = -1;
        int bestLast = -1;
        for (int j = 0; j < N; ++j) {
            for (int cost = 0; cost <= M; ++cost) {
                if (dp[K][j][cost] > bestBenefit) {
                    bestBenefit = dp[K][j][cost];
                    bestCost = cost;
                    bestLast = j;
                } else if (dp[K][j][cost] == bestBenefit && bestBenefit != NEG) {
                    if (cost < bestCost) {
                        bestCost = cost;
                        bestLast = j;
                    }
                }
            }
        }
        
        if (bestBenefit == NEG) {
            cout << "0.0\n\n";
            continue;
        }
        
        // reconstruct
        vector<int> menu(K);
        int day = K;
        int last = bestLast;
        int cost = bestCost;
        while (day > 0) {
            auto [pd, pl, pc, type] = parent[day][last][cost];
            if (type == 0) {
                menu[day-1] = last;
                day = pd;
                last = pl;
                cost = pc;
            } else if (type == 1) {
                menu[day-1] = last;
                day = pd;
                last = pl;
                cost = pc;
            } else if (type == 2) {
                menu[day-1] = last;
                menu[day-2] = last;
                day = pd;
                last = pl;
                cost = pc;
            }
        }
        
        // print benefit
        if (bestBenefit % 2 == 0) {
            cout << bestBenefit/2 << ".0\n";
        } else {
            cout << bestBenefit/2 << ".5\n";
        }
        for (int i = 0; i < K; ++i) {
            if (i) cout << " ";
            cout << menu[i]+1;
        }
        cout << "\n\n";
    }
    
    return 0;
}
