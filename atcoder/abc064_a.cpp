#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int r, g, b;
    cin >> r >> g >> b;
    // form the three-digit number
    int num = r * 100 + g * 10 + b;
    // check if num is a multiple of 4
    if (num % 4 == 0) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
