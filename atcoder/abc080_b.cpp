#include <bits/stdc++.h>
using namespace std;

// Function to compute the sum of digits of n
int digit_sum(int n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10; // Add last digit
        n /= 10;       // Remove last digit
    }
    return sum;
}

int main() {
    int N;
    cin >> N;
    int s = digit_sum(N);
    if (N % s == 0) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
