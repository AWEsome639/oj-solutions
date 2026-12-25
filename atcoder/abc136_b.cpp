#include <bits/stdc++.h>
using namespace std;

// Count numbers <= N with odd number of digits
int main() {
    int N;
    cin >> N;
    int ans = 0;
    // For odd digit lengths: 1, 3, 5, ...
    for (int d = 1; ; d += 2) {
        int low = (int)pow(10, d - 1);
        int high = (int)pow(10, d) - 1;
        if (low > N) break;
        ans += min(N, high) - low + 1;
    }
    cout << ans << endl;
    return 0;
}
