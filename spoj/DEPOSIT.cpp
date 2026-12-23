#include <bits/stdc++.h>
using namespace std;

long long gcdll(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

long long extGcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

long long modInverse(long long a, long long m) {
    long long x, y;
    extGcd(a, m, x, y);
    x %= m;
    if (x < 0) x += m;
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long fib[25];
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < 25; ++i) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    long long r, k, T;
    while (cin >> r && r != 0) {
        cin >> k >> T;

        long long A = fib[r];
        long long B = fib[r + 1] - 1;

        long long ansX = 0, ansY = 0, ansR = 0;

        if (r >= 2 && T >= A) {
            long long C = fib[r - 2];
            long long D = fib[r - 1];

            long long upperY = (T - A) / B;
            if (upperY >= 0) {
                long long g = gcdll(A, B);
                if (T % g == 0) {
                    long long a = A / g;
                    long long b = B / g;
                    long long rhs = (T / g) % a;
                    long long inv = 0;
                    if (a > 1) inv = modInverse(b % a, a);
                    long long y0 = (rhs * inv) % a;

                    if (upperY >= y0) {
                        long long y = y0 + ((upperY - y0) / a) * a;
                        long long x = (T - B * y) / A;
                        if (x > 0 && y > x) {
                            ansX = x;
                            ansY = y;
                            long long first = C * x + D * y;
                            ansR = k * first;
                        }
                    }
                }
            }
        }

        cout << ansX << ' ' << ansY << ' ' << ansR << '\n';
    }

    return 0;
}
