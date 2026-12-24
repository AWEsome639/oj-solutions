#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    bool ok = true;
    for (int i = 1; i < N; ++i) if (A[i] != A[0]) { ok = false; break; }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
