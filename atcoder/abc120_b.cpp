#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    while (b) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    int A, B, K;
    cin >> A >> B >> K;

    int g = gcd(A, B);

    vector<int> divisors;
    // Find all divisors of g
    for (int i = 1; i * i <= g; ++i) {
        if (g % i == 0) {
            divisors.push_back(i);
            if (i != g / i) {
                divisors.push_back(g / i);
            }
        }
    }

    // Sort in descending order
    sort(divisors.rbegin(), divisors.rend());

    // Output the K-th largest
    cout << divisors[K - 1] << endl;

    return 0;
}
