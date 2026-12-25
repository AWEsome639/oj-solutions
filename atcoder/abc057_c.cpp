#include <bits/stdc++.h>
using namespace std;

// Function to count the number of digits in x
int num_digits(long long x) {
    int cnt = 0;
    while (x > 0) {
        ++cnt;
        x /= 10;
    }
    return cnt;
}

int main() {
    long long N;
    cin >> N;
    int ans = 20; // Since N <= 1e10, max digits is 10, so 20 is safe upper bound

    for (long long A = 1; A * A <= N; ++A) {
        if (N % A == 0) {
            long long B = N / A;
            int f = max(num_digits(A), num_digits(B));
            if (f < ans) ans = f;
        }
    }
    cout << ans << endl;
    return 0;
}
