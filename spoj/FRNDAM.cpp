#include <bits/stdc++.h>
using namespace std;

// Function to compute the sum of proper divisors of n
long long sum_proper_divisors(int n) {
    long long sum = 1; // 1 is always a proper divisor
    int sq = (int)sqrt(n);
    for (int d = 2; d <= sq; ++d) {
        if (n % d == 0) {
            int q = n / d;
            if (d != n) sum += d;
            if (q != d && q != n) sum += q;
        }
    }
    return sum;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int X, Y;
        cin >> X >> Y;
        long long sx = sum_proper_divisors(X);
        long long sy = sum_proper_divisors(Y);
        if (sx == Y && sy == X) {
            cout << "Friendship is ideal" << endl;
        } else {
            cout << "Friendship is not ideal" << endl;
        }
    }
    return 0;
}
