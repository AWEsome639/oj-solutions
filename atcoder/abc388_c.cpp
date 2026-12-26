#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    int N;
    cin >> N;
    vector<int> A(N);
    for(int i = 0; i < N; ++i) cin >> A[i];

    long long ans = 0;

    // For each possible bottom mochi (index j), find how many possible top mochi (index i < j)
    // such that A[i] * 2 <= A[j]
    for(int j = 1; j < N; ++j) {
        // Find the first i such that A[i] > A[j] / 2
        // So, valid i are 0 <= i < j and A[i] * 2 <= A[j]
        // That is, A[i] <= A[j] / 2
        int l = 0, r = j;
        while(l < r) {
            int m = (l + r) / 2;
            if(A[m] * 2 <= A[j]) {
                l = m + 1;
            } else {
                r = m;
            }
        }
        // l is the number of valid i (0 <= i < l)
        ans += l;
    }

    cout << ans << '\n';
    return 0;
}
