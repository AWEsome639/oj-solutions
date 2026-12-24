#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> A(N), B(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];

    // Find the maximum of A and the minimum of B
    int l = *max_element(A.begin(), A.end());
    int r = *min_element(B.begin(), B.end());

    // The answer is the number of integers x such that l <= x <= r
    int ans = max(0, r - l + 1);
    cout << ans << endl;
    return 0;
}
