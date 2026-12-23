#include <bits/stdc++.h>
using namespace std;
long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long n;
        cin >> n;
        long long x = n / 2;
        while (x >= 0 && gcdll(x, n) != 1) --x;
        cout << x << '\n';
    }
    return 0;
}
