#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int a, b, c, d;
    cin >> a >> b >> c >> d;

    // Check if A and C can directly communicate
    if (abs(a - c) <= d) {
        cout << "Yes" << endl;
        return 0;
    }

    // Check if A and B can directly communicate AND B and C can directly communicate
    if (abs(a - b) <= d && abs(b - c) <= d) {
        cout << "Yes" << endl;
        return 0;
    }

    // Otherwise, they cannot communicate
    cout << "No" << endl;
    return 0;
}
