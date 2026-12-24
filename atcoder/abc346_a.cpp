#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i + 1 < N; ++i) { if (i) cout << ' '; cout << A[i] * A[i + 1]; }
    cout << "\n";
    return 0;
}
