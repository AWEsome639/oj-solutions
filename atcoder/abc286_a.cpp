#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, P, Q, R, S;
    if (!(cin >> N >> P >> Q >> R >> S)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    int len = Q - P + 1;
    for (int i = 0; i < len; ++i) swap(A[P - 1 + i], A[R - 1 + i]);
    for (int i = 0; i < N; ++i) { if (i) cout << ' '; cout << A[i]; }
    cout << "\n";
    return 0;
}
