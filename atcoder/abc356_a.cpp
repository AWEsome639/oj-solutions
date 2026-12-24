#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, L, R;
    if (!(cin >> N >> L >> R)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) A[i] = i + 1;
    reverse(A.begin() + (L - 1), A.begin() + R);
    for (int i = 0; i < N; ++i) { if (i) cout << ' '; cout << A[i]; }
    cout << "\n";
    return 0;
}
