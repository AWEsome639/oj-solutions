#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> s(10);
    for (int i = 0; i < 10; ++i) cin >> s[i];
    int A = 11, B = 0, C = 11, D = 0;
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j)
            if (s[i][j] == '#') {
                A = min(A, i + 1); B = max(B, i + 1);
                C = min(C, j + 1); D = max(D, j + 1);
            }
    cout << A << " " << B << "\n";
    cout << C << " " << D << "\n";
    return 0;
}
