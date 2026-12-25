#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input N and K
    long long N, K;
    cin >> N >> K;

    // If K == 0, only N is possible
    if (K == 0) {
        cout << N << endl;
        return 0;
    }

    // The process reduces N to the minimal value among N mod K and K - (N mod K)
    long long rem = N % K;
    long long ans = min(rem, K - rem);
    cout << ans << endl;
    return 0;
}
