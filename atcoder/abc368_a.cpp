#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = N - K; i < N; ++i) cout << A[i] << ' ';
    for (int i = 0; i < N - K; ++i) cout << A[i] << (i + 1 == N - K ? '\n' : ' ');
    if (N - K == 0) cout << '\n';
    return 0;
}
