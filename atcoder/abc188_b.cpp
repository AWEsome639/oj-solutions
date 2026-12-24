#include <bits/stdc++.h>
// Inner product checker
// Input: N, A[1..N], B[1..N]
// Output: "Yes" if sum(A[i]*B[i]) == 0, else "No"
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> A(N), B(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];
    long long sum = 0;
    for (int i = 0; i < N; ++i) {
        sum += 1LL * A[i] * B[i];
    }
    if (sum == 0) cout << "Yes\n";
    else cout << "No\n";
    return 0;
}
