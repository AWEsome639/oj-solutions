#include <bits/stdc++.h>
using namespace std;

// Compute GCD of two numbers
long long gcd(long long a, long long b) {
    while (b) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Compute LCM of two numbers
long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}

int main() {
    int n;
    cin >> n;
    for (int machine = 0; machine < n; ++machine) {
        int w;
        cin >> w;
        vector<long long> p(w);
        for (int i = 0; i < w; ++i) {
            cin >> p[i];
        }
        long long res = p[0];
        bool over = false;
        for (int i = 1; i < w; ++i) {
            res = lcm(res, p[i]);
            if (res > 1000000000LL) {
                over = true;
                break;
            }
        }
        if (over || res > 1000000000LL) {
            cout << "More than a billion." << endl;
        } else {
            cout << res << endl;
        }
    }
    return 0;
}
