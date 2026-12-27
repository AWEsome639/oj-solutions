#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int n0, k = 1;
    while (cin >> n0 && n0 != 0) {
        int n1 = 3 * n0;
        string B;
        int n2;
        if (n1 % 2 == 0) {
            B = "even";
            n2 = n1 / 2;
        } else {
            B = "odd";
            n2 = (n1 + 1) / 2;
        }
        int n3 = 3 * n2;
        int Q = n3 / 9;
        cout << k << ". " << B << " " << Q << endl;
        ++k;
    }
    return 0;
}
