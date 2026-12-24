#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long D;
    if (!(cin >> N >> D)) return 0;
    vector<long long> T(N);
    for (int i = 0; i < N; ++i) cin >> T[i];
    for (int i = 1; i < N; ++i) {
        if (T[i] - T[i - 1] <= D) { cout << T[i] << "\n"; return 0; }
    }
    cout << -1 << "\n";
    return 0;
}
