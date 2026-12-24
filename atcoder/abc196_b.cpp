#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string x;
    cin >> x;
    // Find the position of the decimal point
    size_t pos = x.find('.');
    if (pos == string::npos) {
        // No decimal point, output as is
        cout << x << endl;
    } else {
        // Output the part before the decimal point
        cout << x.substr(0, pos) << endl;
    }
    return 0;
}
