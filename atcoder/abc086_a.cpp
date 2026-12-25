#include <bits/stdc++.h>
using namespace std;

// Check if the product of a and b is even or odd
int main() {
    int a, b;
    cin >> a >> b;
    // If either a or b is even, the product is even
    if ((a % 2 == 0) || (b % 2 == 0)) {
        cout << "Even" << endl;
    } else {
        cout << "Odd" << endl;
    }
    return 0;
}
