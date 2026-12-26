#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 1000000007;

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Input
    int N;
    cin >> N;
    vector<long long> C(N);
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
    }

    // Sort C in ascending order
    sort(C.begin(), C.end());

    // Calculate the answer
    long long ans = 1;
    for (int i = 0; i < N; ++i) {
        long long choices = C[i] - i;
        if (choices <= 0) {
            ans = 0;
            break;
        }
        ans = (ans * choices) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
