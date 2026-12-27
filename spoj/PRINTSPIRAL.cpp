#include <bits/stdc++.h>
using namespace std;

// Spiral matrix printer
int main() {
    int T;
    cin >> T;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M;
        cin >> N >> M;
        int total = N * M;
        vector<vector<int>> mat(N, vector<int>(M, 0));
        int num = 1;
        int top = 0, bottom = N - 1, left = 0, right = M - 1;
        while (num <= total) {
            // Go right
            for (int j = left; j <= right && num <= total; ++j)
                mat[top][j] = num++;
            ++top;
            // Go down
            for (int i = top; i <= bottom && num <= total; ++i)
                mat[i][right] = num++;
            --right;
            // Go left
            for (int j = right; j >= left && num <= total; --j)
                mat[bottom][j] = num++;
            --bottom;
            // Go up
            for (int i = bottom; i >= top && num <= total; --i)
                mat[i][left] = num++;
            ++left;
        }
        cout << "Case " << tc << ":\n";
        bool pad = (total > 9);
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                if (j) cout << ' ';
                if (pad)
                    cout << setw(2) << setfill('0') << mat[i][j];
                else
                    cout << mat[i][j];
            }
            cout << '\n';
        }
    }
    return 0;
}
