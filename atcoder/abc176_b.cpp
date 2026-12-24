#include <bits/stdc++.h>
using namespace std;

// Check if a large integer (given as string) is a multiple of 9
int main() {
    string N;
    cin >> N;
    int sum = 0;
    for (char c : N) {
        sum += c - '0'; // Add each digit to sum
    }
    if (sum % 9 == 0) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
