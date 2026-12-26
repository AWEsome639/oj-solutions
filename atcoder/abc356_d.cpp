#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    long long N, M;
    cin >> N >> M;
    
    long long ans = 0;
    // For each bit position i where M has a 1, count how many k in [0, N] have bit i set.
    // popcount(k & M) = sum over bits i of M of (bit i of k).
    // So total sum = sum over bits i of M of (count of k in [0,N] with bit i set).
    
    for (int i = 0; i < 61; i++) {
        if ((M >> i) & 1) {
            // Count numbers in [0, N] with bit i set.
            // Period is 2^(i+1), in each period 2^i numbers have bit i set.
            long long period = 1LL << (i + 1);
            long long full = (N + 1) / period;
            long long rem = (N + 1) % period;
            long long cnt = full * (1LL << i);
            if (rem > (1LL << i)) {
                cnt += rem - (1LL << i);
            }
            ans = (ans + cnt) % MOD;
        }
    }
    
    cout << ans << endl;
    return 0;
}
