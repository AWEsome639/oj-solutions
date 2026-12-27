#include <bits/stdc++.h>
using namespace std;

// Primality test for N <= 1e12 using trial division up to sqrt(N)
bool is_prime(long long N) {
    if (N < 2) return false;
    if (N == 2) return true;
    if (N % 2 == 0) return false;
    for (long long d = 3; d * d <= N && d <= 1000000; d += 2) {
        if (N % d == 0) return false;
    }
    return true;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        long long N;
        cin >> N;
        if (is_prime(N)) {
            cout << N << " is a prime" << endl;
        } else {
            cout << N << " is not a prime" << endl;
        }
    }
    return 0;
}
