#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    cout << A[0];
    for (int i = 1; i < N; ++i) {
        if (A[i] > A[i - 1]) { for (int v = A[i - 1] + 1; v <= A[i]; ++v) cout << ' ' << v; }
        else { for (int v = A[i - 1] - 1; v >= A[i]; --v) cout << ' ' << v; }
    }
    cout << "\n";
    return 0;
}
