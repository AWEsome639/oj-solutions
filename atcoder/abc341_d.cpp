#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers
long long gcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

// Function to compute lcm of two numbers
long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}

// Function to count numbers <= x divisible by exactly one of n or m
long long count(long long x, long long n, long long m, long long l) {
    // Numbers divisible by n: x/n
    // Numbers divisible by m: x/m
    // Numbers divisible by both: x/l
    return x / n + x / m - 2 * (x / l);
}

int main() {
    long long N, M, K;
    cin >> N >> M >> K;
    long long l = lcm(N, M);

    // Binary search for the answer
    long long left = 1, right = 1e18, ans = -1;
    while (left <= right) {
        long long mid = left + (right - left) / 2;
        if (count(mid, N, M, l) >= K) {
            ans = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    cout << ans << endl;
    return 0;
}
