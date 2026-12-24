#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S, T;
    cin >> S >> T;
    // Compare S and T lexicographically
    if (S < T) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
