#include <bits/stdc++.h>
using namespace std;

long long gcd(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        long long a, b, c, k;
        cin >> a >> b >> c >> k;
        long long g = gcd(gcd(a, k - 1), b);
        if (c % g == 0) cout << "Yes\n";
        else cout << "No\n";
    }
    return 0;
}
// Time: O(T log max(a,b,k)), Memory: O(1)
