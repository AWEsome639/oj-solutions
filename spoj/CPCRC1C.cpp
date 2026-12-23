#include <bits/stdc++.h>
using namespace std;

// Returns the sum of digits of all integers from 0 to n.
long long digitSumUpTo(long long n) {
    if (n < 0) return 0;

    long long result = 0;
    long long place = 1;

    while (place <= n) {
        long long higher = n / (place * 10);
        long long current = (n / place) % 10;
        long long lower = n % place;

        // Complete blocks of the current digit position.
        result += higher * 45LL * place;

        // Current digit takes values 0 .. current - 1.
        result += (current * (current - 1) / 2) * place;

        // Current digit equals "current".
        result += current * (lower + 1);

        place *= 10;
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;

    while (cin >> a >> b) {
        if (a == -1 && b == -1) break;

        cout << digitSumUpTo(b) - digitSumUpTo(a - 1) << '\n';
    }

    return 0;
}
