#include <bits/stdc++.h>
using namespace std;

// Check if a 5-digit number is a palindrome
bool is_palindrome(int n) {
    // Extract digits
    int d1 = n / 10000;
    int d2 = (n / 1000) % 10;
    int d3 = (n / 100) % 10;
    int d4 = (n / 10) % 10;
    int d5 = n % 10;
    return d1 == d5 && d2 == d4;
}

int main() {
    int A, B;
    cin >> A >> B;
    int count = 0;
    // Only 5-digit numbers, so loop from A to B
    for (int n = A; n <= B; ++n) {
        if (is_palindrome(n)) {
            ++count;
        }
    }
    cout << count << endl;
    return 0;
}
