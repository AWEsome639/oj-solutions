#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Declare an array to store the five variables
    int x[5];
    // Read the five integers from input
    for (int i = 0; i < 5; ++i) {
        cin >> x[i];
    }
    // Find the position where the value is 0
    for (int i = 0; i < 5; ++i) {
        if (x[i] == 0) {
            // Output the 1-based index
            cout << (i + 1) << endl;
            break;
        }
    }
    return 0;
}
