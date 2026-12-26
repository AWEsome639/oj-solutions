#include <bits/stdc++.h>
using namespace std;

long long gcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

long long sumMultiples(long long n, long long d) {
    long long cnt = n / d;
    return d * cnt * (cnt + 1) / 2;
}

int main() {
    long long N, A, B;
    cin >> N >> A >> B;
    long long total = N * (N + 1) / 2;
    long long lcm = A / gcd(A, B) * B;
    long long ans = total - sumMultiples(N, A) - sumMultiples(N, B) + sumMultiples(N, lcm);
    cout << ans << endl;
    return 0;
}
