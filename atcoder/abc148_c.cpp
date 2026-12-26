#include <bits/stdc++.h>
// Find the least common multiple (LCM) of two numbers
using namespace std;

// Function to compute greatest common divisor (GCD)
int gcd(int a, int b) {
    while (b) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    int A, B;
    cin >> A >> B;
    // LCM(A, B) = A * B / GCD(A, B)
    long long lcm = 1LL * A * B / gcd(A, B);
    cout << lcm << endl;
    return 0;
}
