#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> A(N, vector<int>(N)), B(N, vector<int>(N));
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) cin >> A[i][j];
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) cin >> B[i][j];
    for (int rot = 0; rot < 4; ++rot) {
        bool ok = true;
        for (int i = 0; i < N && ok; ++i)
            for (int j = 0; j < N && ok; ++j)
                if (A[i][j] == 1 && B[i][j] != 1) ok = false;
        if (ok) { cout << "Yes\n"; return 0; }
        vector<vector<int>> C(N, vector<int>(N));
        for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) C[N - 1 - j][i] = A[i][j];
        A = C;
    }
    cout << "No\n";
    return 0;
}
