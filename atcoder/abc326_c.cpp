#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    int N;
    long long M;
    cin >> N >> M;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Sort the coordinates
    sort(A.begin(), A.end());

    // Two pointers to find the maximum number of gifts in any interval of length M
    int ans = 0;
    int l = 0;
    for (int r = 0; r < N; ++r) {
        // Move left pointer so that interval is [A[l], A[r]]
        while (A[r] - A[l] >= M) {
            ++l;
        }
        // Number of gifts in [A[l], A[r]] is (r - l + 1)
        ans = max(ans, r - l + 1);
    }

    // Output the answer
    cout << ans << '\n';
    return 0;
}
