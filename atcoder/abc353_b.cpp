#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, K;
    cin >> N >> K;
    vector<int> A(N);
    for(int i = 0; i < N; ++i) cin >> A[i];

    int ans = 0;
    int empty = K;
    for(int i = 0; i < N; ++i) {
        if(empty < A[i]) {
            // Not enough seats, start the attraction
            ++ans;
            empty = K;
        }
        empty -= A[i];
    }
    // If any group has been guided but the attraction hasn't started yet, start it
    if(empty != K) ++ans;

    cout << ans << endl;
    return 0;
}
