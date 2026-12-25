#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string n;
    cin >> n; // Read the input as a string

    // For each character in the string
    for (char &c : n) {
        if (c == '1') c = '9'; // Replace '1' with '9'
        else if (c == '9') c = '1'; // Replace '9' with '1'
        // No other digits possible as per constraints
    }

    cout << n << endl; // Output the result
    return 0;
}
