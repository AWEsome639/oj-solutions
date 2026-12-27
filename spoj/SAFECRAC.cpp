#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 1000000007;

// Number of digits (0-9)
const int DIGITS = 10;

// Adjacency list for each digit
const vector<vector<int>> adj = {
    {7},        // 0
    {2,4},      // 1
    {1,3,5},    // 2
    {2,6},      // 3
    {1,5,7},    // 4
    {2,4,6,8},  // 5
    {3,5,9},    // 6
    {4,8,0},    // 7
    {5,7,9},    // 8
    {6,8}       // 9
};

// Matrix multiplication (10x10)
vector<vector<int>> mat_mult(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    vector<vector<int>> C(DIGITS, vector<int>(DIGITS, 0));
    for (int i = 0; i < DIGITS; ++i) {
        for (int k = 0; k < DIGITS; ++k) {
            if (A[i][k] == 0) continue;
            for (int j = 0; j < DIGITS; ++j) {
                C[i][j] = (C[i][j] + 1LL * A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

// Matrix exponentiation
vector<vector<int>> mat_pow(vector<vector<int>> base, int exp) {
    vector<vector<int>> res(DIGITS, vector<int>(DIGITS, 0));
    for (int i = 0; i < DIGITS; ++i) res[i][i] = 1;
    while (exp) {
        if (exp & 1) res = mat_mult(res, base);
        base = mat_mult(base, base);
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build transition matrix
    vector<vector<int>> trans(DIGITS, vector<int>(DIGITS, 0));
    for (int i = 0; i < DIGITS; ++i) {
        for (int j : adj[i]) {
            trans[i][j] = 1;
        }
    }

    int T;
    cin >> T;
    vector<int> Ns(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        cin >> Ns[i];
        if (Ns[i] > maxN) maxN = Ns[i];
    }

    for (int idx = 0; idx < T; ++idx) {
        int N = Ns[idx];
        if (N == 1) {
            // Any digit 0-9 is valid
            cout << 10 << '\n';
            continue;
        }
        // Initial vector: all digits possible at length 1
        vector<int> dp(DIGITS, 1);

        // Compute trans^(N-1)
        vector<vector<int>> trans_pow = mat_pow(trans, N-1);

        // Multiply initial vector by trans_pow
        vector<int> res(DIGITS, 0);
        for (int i = 0; i < DIGITS; ++i) {
            for (int j = 0; j < DIGITS; ++j) {
                res[j] = (res[j] + 1LL * dp[i] * trans_pow[i][j]) % MOD;
            }
        }
        int total = 0;
        for (int i = 0; i < DIGITS; ++i) {
            total = (total + res[i]) % MOD;
        }
        cout << total << '\n';
    }
    return 0;
}
