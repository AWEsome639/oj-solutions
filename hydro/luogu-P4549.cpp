#include <bits/stdc++.h>
using namespace std;

long long gcd_ll(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    long long g = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        if (x < 0) x = -x;
        g = gcd_ll(g, x);
    }

    cout << g << '\n';
    return 0;
}
