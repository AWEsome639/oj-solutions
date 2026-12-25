#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;

    // Try all possible price values
    // Since floor(x*0.1) = B, so x >= 10*B, but floor((B+1)*0.1) > B, so x < 10*(B+1)
    // So x in [max(1, max(100*A/8, 10*B)), 10*(B+1)-1]
    // But since A,B <= 100, just try x from 1 to 1000 is enough

    for (int x = 1; x <= 1000; ++x) {
        int tax8 = x * 8 / 100;
        int tax10 = x * 10 / 100;
        if (tax8 == A && tax10 == B) {
            cout << x << endl;
            return 0;
        }
    }
    cout << -1 << endl;
    return 0;
}
