#include <bits/stdc++.h>
using namespace std;

// Function to check if n is prime
bool is_prime(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    int sq = static_cast<int>(sqrt(n));
    for (int i = 3; i <= sq; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    int X;
    cin >> X;
    while (true) {
        if (is_prime(X)) {
            cout << X << endl;
            break;
        }
        ++X;
    }
    return 0;
}
