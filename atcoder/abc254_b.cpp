#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<long long>> a(N);
    for (int i = 0; i < N; ++i) {
        a[i].assign(i + 1, 1);
        for (int j = 1; j < i; ++j) a[i][j] = a[i - 1][j - 1] + a[i - 1][j];
        for (int j = 0; j <= i; ++j) { if (j) cout << ' '; cout << a[i][j]; }
        cout << "\n";
    }
    return 0;
}
