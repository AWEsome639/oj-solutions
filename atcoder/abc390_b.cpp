#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    bool ok = true;
    for (int i = 2; i < N; ++i) {
        __int128 lhs = (__int128)A[i] * A[i - 2];
        __int128 rhs = (__int128)A[i - 1] * A[i - 1];
        if (lhs != rhs) { ok = false; break; }
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
