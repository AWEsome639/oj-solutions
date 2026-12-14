#include <bits/stdc++.h>
using namespace std;

int n, k;

int main() {
    scanf("%d %d", &n, &k);
    vector<bitset<105>> A(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            scanf("%d", &x);
            if (x) A[i].set(j);
        }
    }

    // For each column j, solve M_j b = 0 over GF(2), where
    // M_j[i][l] = A[i][l] XOR (l == i ? A[i][j] : 0).
    vector<vector<bitset<105>>> colBasis(n);
    for (int j = 0; j < n; j++) {
        vector<bitset<105>> mat = A;
        for (int i = 0; i < n; i++) {
            if (A[i][j]) mat[i].flip(i);
        }
        vector<int> where(n, -1);
        int row = 0;
        for (int col = 0; col < n; col++) {
            int sel = row;
            while (sel < n && !mat[sel][col]) sel++;
            if (sel == n) continue;
            swap(mat[row], mat[sel]);
            for (int i = 0; i < n; i++) {
                if (i != row && mat[i][col]) mat[i] ^= mat[row];
            }
            where[col] = row;
            row++;
        }
        for (int f = 0; f < n; f++) {
            if (where[f] != -1) continue;
            bitset<105> v;
            v.set(f);
            for (int c = 0; c < n; c++) {
                if (where[c] != -1 && mat[where[c]][f]) v.set(c);
            }
            colBasis[j].push_back(v);
        }
    }

    // Enumerate all nullspace vectors for each column, record weights.
    vector<vector<int>> weights(n);
    vector<vector<bitset<105>>> vecs(n);
    for (int j = 0; j < n; j++) {
        int d = (int)colBasis[j].size();
        for (int mask = 0; mask < (1 << d); mask++) {
            bitset<105> v;
            for (int b = 0; b < d; b++) {
                if (mask >> b & 1) v ^= colBasis[j][b];
            }
            weights[j].push_back((int)v.count());
            vecs[j].push_back(v);
        }
    }

    vector<vector<char>> dp(n + 1, vector<char>(k + 1, 0));
    dp[0][0] = 1;
    for (int j = 0; j < n; j++) {
        for (int w = 0; w <= k; w++) {
            if (!dp[j][w]) continue;
            for (size_t t = 0; t < weights[j].size(); t++) {
                int nw = w + weights[j][t];
                if (nw <= k) dp[j + 1][nw] = 1;
            }
        }
    }

    if (!dp[n][k]) {
        printf("-1\n");
        return 0;
    }

    vector<bitset<105>> B(n);
    int w = k;
    for (int j = n - 1; j >= 0; j--) {
        for (size_t t = 0; t < weights[j].size(); t++) {
            int pw = w - weights[j][t];
            if (pw >= 0 && dp[j][pw]) {
                B[j] = vecs[j][t];
                w = pw;
                break;
            }
        }
    }

    printf("1\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d%c", (int)B[j][i], j + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
// Time: O(n^3 / 64 + n * 2^d * k), Memory: O(n*k)
