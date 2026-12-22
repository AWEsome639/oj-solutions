#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        int best_x = 2, best_sum = 0;
        for (int x = 2; x <= n; ++x) {
            int k = n / x;
            int sum = x * k * (k + 1) / 2;
            if (sum > best_sum || (sum == best_sum && x < best_x)) {
                best_sum = sum;
                best_x = x;
            }
        }
        cout << best_x << '\n';
    }
}