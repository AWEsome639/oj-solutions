#include <bits/stdc++.h>
using namespace std;

// Check if the digit 9 is present in a two-digit number
int main() {
    int N;
    cin >> N;
    // Extract tens and ones digits
    int tens = N / 10;
    int ones = N % 10;
    // Check if either digit is 9
    if (tens == 9 || ones == 9) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
