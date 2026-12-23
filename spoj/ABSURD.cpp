#include <bits/stdc++.h>
using namespace std;

long long absurdity(long long n) {
    while (n % 10 == 0) n /= 10;

    long long t = n;
    int digits = 0;
    while (t > 0) {
        ++digits;
        t /= 10;
    }

    int last = n % 10;
    return (last == 5) ? (2LL * digits - 1) : (2LL * digits);
}

bool hasNonZeroLast(long long lo, long long hi) {
    if (lo > hi) return false;

    for (long long x = lo; x <= hi && x <= lo + 9; ++x) {
        if (x % 10 != 0) return true;
    }
    return false;
}

bool hasFiveLast(long long lo, long long hi) {
    if (lo > hi) return false;

    long long add = (5 - (lo % 10) + 10) % 10;
    long long x = lo + add;
    return x <= hi;
}

bool isAbsurd(long long c) {
    long long k = absurdity(c);

    long long left = (19 * c + 19) / 20;
    long long right = (21 * c) / 20;

    long long p10[14];
    p10[0] = 1;
    for (int i = 1; i < 14; ++i) {
        p10[i] = p10[i - 1] * 10;
    }

    for (int z = 0; z <= 12; ++z) {
        long long p = p10[z];

        long long lowY = (left + p - 1) / p;
        long long highY = right / p;
        if (lowY > highY) continue;

        for (int b = 1; b <= 12; ++b) {
            long long lowB = p10[b - 1];
            long long highB = p10[b] - 1;

            long long lo = max(lowY, lowB);
            long long hi = min(highY, highB);
            if (lo > hi) continue;

            if (2LL * b < k && hasNonZeroLast(lo, hi)) return true;
            if (2LL * b - 1 < k && hasFiveLast(lo, hi)) return true;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        long long c;
        cin >> c;

        cout << (isAbsurd(c) ? "absurd" : "not absurd") << '\n';
    }

    return 0;
}
