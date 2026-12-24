#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, D;
    if (!(cin >> N >> D)) return 0;
    vector<int> T(N), L(N);
    for (int i = 0; i < N; ++i) cin >> T[i] >> L[i];
    for (int k = 1; k <= D; ++k) {
        int best = 0;
        for (int i = 0; i < N; ++i) best = max(best, T[i] * (L[i] + k));
        cout << best << "\n";
    }
    return 0;
}
