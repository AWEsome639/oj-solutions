#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    long long ans = 0;
    for (int i = 0; i < M; ++i) { int b; cin >> b; ans += A[b - 1]; }
    cout << ans << "\n";
    return 0;
}
