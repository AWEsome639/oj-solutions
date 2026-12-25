#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string s;
    cin >> s;
    int A = s[0] - '0';
    int B = s[1] - '0';
    int C = s[2] - '0';
    int D = s[3] - '0';

    // Try all combinations of + and -
    for (int i = 0; i < 8; ++i) {
        int res = A;
        char op1 = (i & 4) ? '-' : '+';
        char op2 = (i & 2) ? '-' : '+';
        char op3 = (i & 1) ? '-' : '+';

        if (op1 == '+') res += B; else res -= B;
        if (op2 == '+') res += C; else res -= C;
        if (op3 == '+') res += D; else res -= D;

        if (res == 7) {
            cout << A << op1 << B << op2 << C << op3 << D << "=7" << endl;
            return 0;
        }
    }
    // The problem guarantees a solution, so we never reach here
    return 0;
}
