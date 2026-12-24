#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    if (!(cin >> R >> C)) return 0;
    vector<string> B(R);
    for (int i = 0; i < R; ++i) cin >> B[i];
    vector<string> A = B;
    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j) {
            if (B[i][j] >= '1' && B[i][j] <= '9') {
                int p = B[i][j] - '0';
                for (int x = 0; x < R; ++x)
                    for (int y = 0; y < C; ++y)
                        if (abs(x - i) + abs(y - j) <= p) A[x][y] = '.';
            }
        }
    for (int i = 0; i < R; ++i) cout << A[i] << "\n";
    return 0;
}
