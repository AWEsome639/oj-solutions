#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, X, Y, Z;
    if (!(cin >> N >> X >> Y >> Z)) return 0;
    vector<int> A(N + 1), B(N + 1), idx(N);
    for (int i = 1; i <= N; ++i) cin >> A[i];
    for (int i = 1; i <= N; ++i) cin >> B[i];
    for (int i = 0; i < N; ++i) idx[i] = i + 1;
    vector<char> ok(N + 1, 0);
    sort(idx.begin(), idx.end(), [&](int p, int q) { return A[p] != A[q] ? A[p] > A[q] : p < q; });
    for (int k = 0; k < X; ++k) ok[idx[k]] = 1;
    sort(idx.begin(), idx.end(), [&](int p, int q) { return B[p] != B[q] ? B[p] > B[q] : p < q; });
    int got = 0;
    for (int k = 0; k < N && got < Y; ++k) if (!ok[idx[k]]) { ok[idx[k]] = 1; ++got; }
    sort(idx.begin(), idx.end(), [&](int p, int q) {
        int sp = A[p] + B[p], sq = A[q] + B[q];
        return sp != sq ? sp > sq : p < q;
    });
    got = 0;
    for (int k = 0; k < N && got < Z; ++k) if (!ok[idx[k]]) { ok[idx[k]] = 1; ++got; }
    for (int i = 1; i <= N; ++i) if (ok[i]) cout << i << "\n";
    return 0;
}
