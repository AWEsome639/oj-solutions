#include <bits/stdc++.h>
using namespace std;

// Precompute last digits of Fibonacci numbers modulo 10 for Pisano period 60
int main() {
    int lastDigits[60];
    lastDigits[0] = 0;
    lastDigits[1] = 1;
    for (int i = 2; i < 60; ++i) {
        lastDigits[i] = (lastDigits[i-1] + lastDigits[i-2]) % 10;
    }
    int t;
    cin >> t;
    while (t--) {
        long long N;
        cin >> N;
        int idx = (N - 1) % 60;
        cout << lastDigits[idx] << '\n';
    }
    return 0;
}
