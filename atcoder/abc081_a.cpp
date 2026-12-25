#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string s;
    cin >> s; // Read the input string

    int count = 0;
    // Loop through each character and count '1's
    for (char c : s) {
        if (c == '1') count++;
    }

    cout << count << endl; // Output the result
    return 0;
}
