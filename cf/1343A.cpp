#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        long long n; cin >> n;
        for (int k = 2; ; ++k) {
            long long d = (1LL << k) - 1;
            if (n % d == 0) {
                cout << n / d << '\n';
                break;
            }
        }
    }
}