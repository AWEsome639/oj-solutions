#include <bits/stdc++.h>
using namespace std;

// Compute double factorial (2n-1)!! for n in [0,17]
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        // For n=0, answer is 1
        long long res = 1;
        for (int i = 1; i <= n; ++i) {
            res *= (2 * i - 1);
        }
        cout << res << '\n';
    }
    return 0;
}
