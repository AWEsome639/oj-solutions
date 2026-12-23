#include <bits/stdc++.h>
using namespace std;

int main(){
    int m;
    while(scanf("%d", &m) == 1 && m > 0){
        vector<int> p(m), ar(m);
        // w[i][j] = remaining fraction of price of j when bought after i
        vector<vector<double> > w(m, vector<double>(m, 1.0));
        for(int i = 0; i < m; i++){
            int n;
            scanf("%d %d %d", &p[i], &ar[i], &n);
            for(int k = 0; k < n; k++){
                int x, y;
                scanf("%d %d", &x, &y);
                w[i][x - 1] = 1.0 - y / 100.0;
            }
        }

        int full = 1 << m;
        // disc[mask * m + j] = product of discounts on j from all pizzas in mask
        vector<double> disc((size_t)full * m, 1.0);
        vector<int> area(full, 0);
        for(int mask = 1; mask < full; mask++){
            int lb = mask & (-mask);      // lowest set bit
            int i0 = 0;
            while(((lb >> i0) & 1) == 0) i0++;   // its index, no builtins used
            int rest = mask ^ lb;
            for(int j = 0; j < m; j++)
                disc[(size_t)mask * m + j] = disc[(size_t)rest * m + j] * w[i0][j];
            area[mask] = area[rest] + ar[i0];
        }

        vector<double> dp(full, 1e18);
        dp[0] = 0.0;
        double ans = 1e18;
        for(int mask = 0; mask < full; mask++){
            if(dp[mask] >= 1e17) continue;
            if(mask){
                double r = dp[mask] / (double)area[mask];
                if(r < ans) ans = r;
            }
            for(int j = 0; j < m; j++){
                if(mask & (1 << j)) continue;
                int nm = mask | (1 << j);
                double cost = dp[mask] + (double)p[j] * disc[(size_t)mask * m + j];
                if(cost < dp[nm]) dp[nm] = cost;
            }
        }
        printf("%.4f\n", ans);
    }
    return 0;
}
