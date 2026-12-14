#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

typedef vector<vector<long long>> Mat;

Mat mul(const Mat &A, const Mat &B, int k) {
    Mat C(k, vector<long long>(k, 0));
    for (int i = 0; i < k; i++) {
        for (int t = 0; t < k; t++) {
            if (A[i][t] == 0) continue;
            long long a = A[i][t];
            for (int j = 0; j < k; j++) {
                C[i][j] = (C[i][j] + a * B[t][j]) % MOD;
            }
        }
    }
    return C;
}

int main() {
    string nstr;
    int k;
    cin >> nstr >> k;
    Mat M(k, vector<long long>(k));
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++) {
            long long x; cin >> x; M[i][j] = x % MOD;
        }
    Mat R(k, vector<long long>(k, 0));
    for (int i = 0; i < k; i++) R[i][i] = 1;
    for (char c : nstr) {
        R = mul(R, R, k);
        if (c == '1') R = mul(R, M, k);
    }
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            cout << R[i][j] << (j + 1 == k ? '\n' : ' ');
        }
    }
    return 0;
}
// Time: O(|n| k^3), Memory: O(k^2)
