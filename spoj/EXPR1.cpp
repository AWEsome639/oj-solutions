#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int OFFSET = 180;
const int MAXV = 361;

int dp[20][20][MAXV]; // F[l][r][value+180] = min parens inside
int top[20][MAXV];    // T[r][value+180] = min parens for prefix 0..r

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d;
    cin >> d;
    while (d--) {
        int n, k;
        cin >> n >> k;
        string E;
        cin >> E;

        int t = n / 2;
        vector<int> v(t);
        vector<char> op(t); // op[0] = unary sign, op[i] for i>=1 binary

        for (int i = 0; i < t; i++) {
            v[i] = E[2*i+1] - '0';
            op[i] = E[2*i];
        }

        // init dp
        for (int i = 0; i < t; i++)
            for (int j = 0; j < t; j++)
                for (int val = 0; val < MAXV; val++)
                    dp[i][j][val] = INF;

        // base: single digit
        for (int i = 0; i < t; i++) {
            dp[i][i][v[i] + OFFSET] = 0;
        }

        // interval DP by length
        for (int len = 2; len <= t; len++) {
            for (int l = 0; l + len - 1 < t; l++) {
                int r = l + len - 1;
                // choose root operator s_k, k in l+1..r
                for (int k = l + 1; k <= r; k++) {
                    // left interval [l, k-1], right [k, r]
                    for (int vl = 0; vl < MAXV; vl++) {
                        if (dp[l][k-1][vl] == INF) continue;
                        int valL = vl - OFFSET;
                        for (int vr = 0; vr < MAXV; vr++) {
                            if (dp[k][r][vr] == INF) continue;
                            int valR = vr - OFFSET;
                            int val;
                            if (op[k] == '+') val = valL + valR;
                            else val = valL - valR;
                            if (val < -180 || val > 180) continue;
                            int add = (k < r) ? 1 : 0; // right child compound needs parens
                            int cost = dp[l][k-1][vl] + dp[k][r][vr] + add;
                            int idx = val + OFFSET;
                            if (cost < dp[l][r][idx]) dp[l][r][idx] = cost;
                        }
                    }
                }
            }
        }

        // init top
        for (int i = 0; i < t; i++)
            for (int val = 0; val < MAXV; val++)
                top[i][val] = INF;

        // r == 0
        int val0 = (op[0] == '+') ? v[0] : -v[0];
        if (val0 >= -180 && val0 <= 180) top[0][val0 + OFFSET] = 0;

        // r >= 1
        for (int r = 1; r < t; r++) {
            // case (a): unary s0 applied to whole group [0..r]
            for (int val = 0; val < MAXV; val++) {
                if (dp[0][r][val] == INF) continue;
                int vv = val - OFFSET;
                int nv = (op[0] == '+') ? vv : -vv;
                if (nv < -180 || nv > 180) continue;
                int cost = dp[0][r][val] + 1; // outer parens
                int idx = nv + OFFSET;
                if (cost < top[r][idx]) top[r][idx] = cost;
            }

            // case (b): split at k in 1..r
            for (int k = 1; k <= r; k++) {
                // left T[k-1], right F[k][r]
                for (int vt = 0; vt < MAXV; vt++) {
                    if (top[k-1][vt] == INF) continue;
                    int valT = vt - OFFSET;
                    for (int vf = 0; vf < MAXV; vf++) {
                        if (dp[k][r][vf] == INF) continue;
                        int valF = vf - OFFSET;
                        int val;
                        if (op[k] == '+') val = valT + valF;
                        else val = valT - valF;
                        if (val < -180 || val > 180) continue;
                        int add = (k < r) ? 1 : 0;
                        int cost = top[k-1][vt] + dp[k][r][vf] + add;
                        int idx = val + OFFSET;
                        if (cost < top[r][idx]) top[r][idx] = cost;
                    }
                }
            }
        }

        int ans = top[t-1][k + OFFSET];
        if (ans >= INF) cout << "NO\n";
        else cout << ans << "\n";
    }

    return 0;
}
