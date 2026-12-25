#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    char X, Y;
    // Read two characters
    cin >> X >> Y;
    // Convert 'A'-'F' to integer values 10-15
    int x = X - 'A' + 10;
    int y = Y - 'A' + 10;
    // Compare and output result
    if (x < y) cout << "<" << endl;
    else if (x > y) cout << ">" << endl;
    else cout << "=" << endl;
    return 0;
}
