#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    long long k;
    cin >> n >> k;
    long long r = n;   // rank of n among survivors (1-based)
    long long m = n;   // number of survivors
    for (int op = 1; ; op++) {
        if (m < k) { cout << 0 << "\n"; return 0; }
        if (r % k == 0) { cout << op << "\n"; return 0; }
        r = r - r / k;
        m = m - m / k;
        if (m <= 0) { cout << 0 << "\n"; return 0; }
    }
}
// Time: O(log_k n), Memory: O(1)
