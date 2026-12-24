#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int a, b, c;
    cin >> a >> b >> c;
    // If all three numbers are the same, output that number
    if (a == b && b == c) {
        cout << a << endl;
    }
    // If a and b are the same, output c
    else if (a == b) {
        cout << c << endl;
    }
    // If b and c are the same, output a
    else if (b == c) {
        cout << a << endl;
    }
    // If a and c are the same, output b
    else if (a == c) {
        cout << b << endl;
    }
    // Otherwise, output 0
    else {
        cout << 0 << endl;
    }
    return 0;
}
