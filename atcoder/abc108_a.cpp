#include <bits/stdc++.h>
using namespace std;

// Count the number of ways to choose a pair of an even number and an odd number from 1 to K (inclusive)
int main() {
    int K;
    cin >> K;
    // Number of odd numbers between 1 and K
    int odd = (K + 1) / 2;
    // Number of even numbers between 1 and K
    int even = K / 2;
    // Each pair (even, odd) is unordered, so total ways is even * odd
    cout << even * odd << endl;
    return 0;
}
