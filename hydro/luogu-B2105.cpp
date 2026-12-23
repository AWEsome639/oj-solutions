#include <bits/stdc++.h>
using namespace std;

int main() {
    // Read dimensions of matrices
    int n, m, k;
    cin >> n >> m >> k;

    // Read matrix A
    vector<vector<int>> A(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> A[i][j];
        }
    }

    // Read matrix B
    vector<vector<int>> B(m, vector<int>(k));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < k; ++j) {
            cin >> B[i][j];
        }
    }

    // Initialize matrix C with zeros
    vector<vector<int>> C(n, vector<int>(k, 0));

    // Compute matrix multiplication
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < k; ++j) {
            for (int l = 0; l < m; ++l) {
                C[i][j] += A[i][l] * B[l][j];
            }
        }
    }

    // Output matrix C
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < k; ++j) {
            cout << C[i][j];
            if (j < k - 1) cout << " ";
        }
        cout << endl;
    }

    return 0;
}
