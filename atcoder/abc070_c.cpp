#include <bits/stdc++.h>
using namespace std;

// Compute gcd of two numbers (Euclidean algorithm)
long long gcd(long long a, long long b) {
    while (b) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Compute lcm of two numbers
long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}

int main() {
    int N;
    cin >> N;
    vector<long long> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    long long ans = T[0];
    for (int i = 1; i < N; ++i) {
        ans = lcm(ans, T[i]);
    }
    cout << ans << endl;
    return 0;
}
