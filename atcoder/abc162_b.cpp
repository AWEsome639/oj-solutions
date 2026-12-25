#include <bits/stdc++.h>
using namespace std;

// Function to compute sum of arithmetic progression from l to r
long long sum_range(long long l, long long r) {
    return (r - l + 1) * (l + r) / 2;
}

int main() {
    // Read input
    long long N;
    cin >> N;

    // Total sum from 1 to N
    long long total = N * (N + 1) / 2;

    // Count of numbers divisible by 3
    long long cnt3 = N / 3;
    // Count of numbers divisible by 5
    long long cnt5 = N / 5;
    // Count of numbers divisible by 15
    long long cnt15 = N / 15;

    // Sum of numbers divisible by 3
    long long sum3 = 3 * cnt3 * (cnt3 + 1) / 2;
    // Sum of numbers divisible by 5
    long long sum5 = 5 * cnt5 * (cnt5 + 1) / 2;
    // Sum of numbers divisible by 15
    long long sum15 = 15 * cnt15 * (cnt15 + 1) / 2;

    // Subtract numbers replaced by Fizz, Buzz, FizzBuzz
    // Add back those divisible by both 3 and 5 (i.e., 15)
    long long ans = total - sum3 - sum5 + sum15;

    cout << ans << endl;
    return 0;
}
