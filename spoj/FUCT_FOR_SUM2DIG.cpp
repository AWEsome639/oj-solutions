#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    bool found = false;
    for (int a = 1; a <= 9; ++a) {
        for (int b = 0; b <= 9; ++b) {
            if (a + b == n) {
                cout << a << b << " = " << a << " + " << b << " = " << n << endl;
                found = true;
            }
        }
    }
    if (!found)
        cout << "NO" << endl;
    return 0;
}