#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        if (n < 0) {
            cout << "accept positive integer only!" << endl;
        } else if (n == 0) {
            cout << "0!=1" << endl;
        } else if (n == 1) {
            cout << "1!=1" << endl;
        } else {
            cout << n << "!=";
            unsigned long long fact = 1;
            for (int i = 1; i <= n; ++i) {
                cout << i;
                if (i != n) cout << "*";
                fact *= i;
            }
            cout << "=" << fact << endl;
        }
    }
    return 0;
}