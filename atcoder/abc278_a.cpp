#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) {
        int val = (i + K < N) ? A[i + K] : 0;
        if (i) cout << ' ';
        cout << val;
    }
    cout << "\n";
    return 0;
}
