#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> A(M), sum(M, 0);
    for (int j = 0; j < M; ++j) cin >> A[j];
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j) { long long x; cin >> x; sum[j] += x; }
    bool ok = true;
    for (int j = 0; j < M; ++j) if (sum[j] < A[j]) ok = false;
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
