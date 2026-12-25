#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers
long long gcd(long long a, long long b) {
    while (b) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to compute lcm of two numbers
long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}

// Function to count numbers in [1, n] divisible by x
long long count_div(long long n, long long x) {
    if (x == 0) return 0;
    return n / x;
}

// Function to count numbers in [A, B] divisible by x
long long count_div_range(long long A, long long B, long long x) {
    return count_div(B, x) - count_div(A - 1, x);
}

int main() {
    long long A, B, C, D;
    cin >> A >> B >> C >> D;

    long long l = lcm(C, D);

    // Total numbers in [A, B]
    long long total = B - A + 1;

    // Numbers divisible by C in [A, B]
    long long cntC = count_div_range(A, B, C);

    // Numbers divisible by D in [A, B]
    long long cntD = count_div_range(A, B, D);

    // Numbers divisible by both C and D in [A, B]
    long long cntCD = count_div_range(A, B, l);

    // Inclusion-Exclusion Principle
    long long ans = total - cntC - cntD + cntCD;

    cout << ans << endl;
    return 0;
}
