#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<string> A(N), B(M);

    // Read image A
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    // Read image B
    for (int i = 0; i < M; ++i) {
        cin >> B[i];
    }

    // Try all possible positions (i, j) where B can be placed in A
    for (int i = 0; i <= N - M; ++i) {
        for (int j = 0; j <= N - M; ++j) {
            bool match = true;
            // Check if B matches A at position (i, j)
            for (int x = 0; x < M; ++x) {
                for (int y = 0; y < M; ++y) {
                    if (A[i + x][j + y] != B[x][y]) {
                        match = false;
                        break;
                    }
                }
                if (!match) break;
            }
            if (match) {
                cout << "Yes\n";
                return 0;
            }
        }
    }
    cout << "No\n";
    return 0;
}
