#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N;
    cin >> N;
    vector<int> A(N);
    for(int i = 0; i < N; ++i) cin >> A[i];

    int ans = INT_MAX;
    // There are (N-1) possible cut points between elements
    // Use bitmask to represent where to cut (1 means cut after that position)
    for(int mask = 0; mask < (1 << (N-1)); ++mask) {
        int cur_or = 0;
        int cur_xor = 0;
        for(int i = 0; i < N; ++i) {
            cur_or |= A[i];
            // If there is a cut after position i, or at the end
            if(i == N-1 || (mask & (1 << i))) {
                cur_xor ^= cur_or;
                cur_or = 0;
            }
        }
        ans = min(ans, cur_xor);
    }
    cout << ans << endl;
    return 0;
}
