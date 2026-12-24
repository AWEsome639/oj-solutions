#include <bits/stdc++.h>
using namespace std;

// Check if adding A and B causes any carry at any digit
int main() {
    // Read input
    long long A, B;
    cin >> A >> B;

    // Check each digit from least significant to most significant
    while (A > 0 || B > 0) {
        int da = A % 10;
        int db = B % 10;
        if (da + db >= 10) {
            cout << "Hard" << endl;
            return 0;
        }
        A /= 10;
        B /= 10;
    }
    cout << "Easy" << endl;
    return 0;
}
