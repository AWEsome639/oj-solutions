#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K, X;
    if (!(cin >> N >> K >> X)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    vector<int> B;
    for (int i = 0; i < K; ++i) B.push_back(A[i]);
    B.push_back(X);
    for (int i = K; i < N; ++i) B.push_back(A[i]);
    for (int i = 0; i < (int)B.size(); ++i) { if (i) cout << ' '; cout << B[i]; }
    cout << "\n";
    return 0;
}
