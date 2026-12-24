#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C, A[3][3];
    if (!(cin >> R >> C)) return 0;
    for (int i = 1; i <= 2; ++i)
        for (int j = 1; j <= 2; ++j) cin >> A[i][j];
    cout << A[R][C] << "\n";
    return 0;
}
