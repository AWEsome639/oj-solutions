#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    int mx = *max_element(A.begin(), A.end());
    int ans = -1;
    for (int x : A) if (x < mx) ans = max(ans, x);
    cout << ans << "\n";
    return 0;
}
