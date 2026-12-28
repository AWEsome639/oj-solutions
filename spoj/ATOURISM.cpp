#include <bits/stdc++.h>
using namespace std;
static const int MOD = 10000000;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<array<int,3>> tests(T);
    int maxP = 0, maxQ = 0;
    for (int i = 0; i < T; i++) {
        cin >> tests[i][0] >> tests[i][1] >> tests[i][2];
        maxP = max(maxP, tests[i][0]);
        maxQ = max(maxQ, tests[i][1]);
    }
    // powT[j][t] = coefficient of y^t in (1+y+y^2)^j mod MOD
    vector<vector<int>> powT(maxP + 1, vector<int>(maxQ + 1, 0));
    powT[0][0] = 1 % MOD;
    for (int j = 1; j <= maxP; j++) {
        const vector<int>& pr = powT[j - 1];
        vector<int>& cu = powT[j];
        for (int t = 0; t <= maxQ; t++) {
            long long v = pr[t];
            if (t >= 1) v += pr[t - 1];
            if (t >= 2) v += pr[t - 2];
            cu[t] = (int)(v % MOD);
        }
    }
    int NMAX = maxP + 15, RMAX = 15;
    vector<vector<int>> comb(NMAX + 1, vector<int>(RMAX + 1, 0));
    comb[0][0] = 1 % MOD;
    for (int n = 1; n <= NMAX; n++) {
        comb[n][0] = 1 % MOD;
        for (int r = 1; r <= RMAX; r++) {
            comb[n][r] = (comb[n - 1][r] + comb[n - 1][r - 1]) % MOD;
        }
    }
    const vector<pair<int,int>> NI = {{0,1},{0,2},{1,0},{1,1},{1,2}};
    const vector<pair<int,int>> NO = {{0,1},{1,0},{1,1},{1,2}};
    auto mulPoly = [](const vector<vector<int>>& A, const vector<pair<int,int>>& B, int xdeg, int ydeg) {
        vector<vector<int>> C(xdeg + 2, vector<int>(ydeg + 3, 0));
        for (int a = 0; a < (int)A.size(); a++)
            for (int b = 0; b < (int)A[a].size(); b++) if (A[a][b])
                for (auto& pr : B) {
                    C[a + pr.first][b + pr.second] = (C[a + pr.first][b + pr.second] + A[a][b]) % MOD;
                }
        return C;
    };
    for (int idx = 0; idx < T; idx++) {
        int p = tests[idx][0], q = tests[idx][1], k = tests[idx][2];
        long long ans = 0;
        if (k == 0) {
            if (p == 0) {
                ans = (q == 0) ? 1 : 0;
            } else {
                long long v = powT[p - 1][q];
                if (q >= 1) v += 2LL * powT[p - 1][q - 1];
                if (q >= 2) v += powT[p - 1][q - 2];
                ans = v % MOD;
            }
            cout << ans % MOD << '\n';
            continue;
        }
        if (p + q == 0) { cout << 0 << '\n'; continue; }
        for (int r = 1; r <= k; r++) {
            for (int a = 0; a <= 1; a++) {
                for (int b = 0; b <= 1; b++) {
                    if (r == 1 && a == 1 && b == 1) continue;
                    int bound = (r == 1) ? ((a || b) ? 1 : 0) : (a + b);
                    int internalRuns = r - bound;
                    int extra = k - r;
                    if (extra < 0 || extra > internalRuns) continue;
                    int ways = comb[internalRuns][extra];
                    int numI = r - 1;
                    int numO = (1 - a) + (1 - b);
                    int M = numI + numO;
                    vector<vector<int>> num(1, vector<int>(1, 1));
                    int curX = 0, curY = 0;
                    for (int i = 0; i < numI; i++) {
                        num = mulPoly(num, NI, curX, curY);
                        curX++; curY += 2;
                    }
                    for (int i = 0; i < numO; i++) {
                        num = mulPoly(num, NO, curX, curY);
                        curX++; curY += 2;
                    }
                    long long val = 0;
                    for (int aa = 0; aa < (int)num.size(); aa++) {
                        for (int bb = 0; bb < (int)num[aa].size(); bb++) {
                            int nv = num[aa][bb];
                            if (!nv) continue;
                            int j = p - aa;
                            int t = q - bb;
                            if (j < 0 || t < 0 || t > 2 * j) continue;
                            long long binom = comb[j + M - 1][M - 1];
                            long long term = (long long)nv * binom % MOD * powT[j][t] % MOD;
                            val += term;
                            if (val >= (long long)MOD * MOD) val %= MOD;
                        }
                    }
                    val %= MOD;
                    ans = (ans + (long long)ways * val) % MOD;
                }
            }
        }
        cout << ans % MOD << '\n';
    }
    return 0;
}
