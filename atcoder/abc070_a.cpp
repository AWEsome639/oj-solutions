#include <bits/stdc++.h>
using namespace std;

int main() {
    // Read the three-digit integer N
    int N;
    cin >> N;

    // Extract hundreds, tens, and units digits
    int a = N / 100;        // hundreds digit
    int b = (N / 10) % 10;  // tens digit (not used)
    int c = N % 10;         // units digit

    // Check if the number is palindromic
    if (a == c) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
