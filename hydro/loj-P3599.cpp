#include <bits/stdc++.h>
using namespace std;

static bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; (long long)i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

static void solveTask1(int n) {
    if (n == 1) {
        cout << "2 1\n";
        return;
    }

    // For odd n > 1, no valid construction exists.
    if (n % 2 == 1) {
        cout << "0\n";
        return;
    }

    // For even n, the prefix sums become 0, 1, -1, 2, -2, ...
    cout << "2";
    for (int i = 1; i <= n; ++i) {
        int value;
        if (i % 2 == 1) {
            value = n - i + 1;
        } else {
            value = i - 1;
        }
        cout << ' ' << value;
    }
    cout << '\n';
}

static void solveTask2(int n) {
    if (n == 1) {
        cout << "2 1\n";
        return;
    }

    // The only composite n with a valid construction is 4.
    if (n == 4) {
        cout << "2 1 3 2 4\n";
        return;
    }

    if (!isPrime(n)) {
        cout << "0\n";
        return;
    }

    // For prime n, make the prefix products 1, 2, ..., n-1, 0.
    // a[1] = 1, a[i] = i / (i - 1) mod n, a[n] = n.
    // Linear-time modular inverses (n is prime): inv[i] = -(n/i)*inv[n%i] mod n.
    vector<int> inv(n);
    inv[1] = 1;
    for (int i = 2; i < n; ++i) {
        inv[i] = (int)((long long)(n - n / i) * inv[n % i] % n);
    }
    cout << "2 1";
    for (int i = 2; i <= n - 1; ++i) {
        long long value = (long long)i * inv[i - 1] % n;
        cout << ' ' << value;
    }
    cout << ' ' << n << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int X, T;
    if (!(cin >> X >> T)) return 0;

    while (T--) {
        int n;
        if (!(cin >> n)) break;

        if (X == 1) {
            solveTask1(n);
        } else {
            solveTask2(n);
        }
    }

    return 0;
}
