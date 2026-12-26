#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    vector<int> L(N), R(N);
    for (int i = 0; i < N; ++i) {
        if (i == 0)
            L[i] = min(A[i], 1);
        else
            L[i] = min(A[i], L[i - 1] + 1);
    }
    for (int i = N - 1; i >= 0; --i) {
        if (i == N - 1)
            R[i] = min(A[i], 1);
        else
            R[i] = min(A[i], R[i + 1] + 1);
    }
    int ans = 0;
    for (int i = 0; i < N; ++i) ans = max(ans, min(L[i], R[i]));
    cout << ans << '\n';
    return 0;
}
