#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    int ans = 0;
    while (true) {
        int p1 = -1, p2 = -1;
        for (int i = 0; i < N; ++i) {
            if (A[i] > 0 && (p1 == -1 || A[i] > A[p1])) { p2 = p1; p1 = i; }
            else if (A[i] > 0 && (p2 == -1 || A[i] > A[p2])) p2 = i;
        }
        if (p2 == -1) break;
        --A[p1]; --A[p2]; ++ans;
    }
    cout << ans << "\n";
    return 0;
}
