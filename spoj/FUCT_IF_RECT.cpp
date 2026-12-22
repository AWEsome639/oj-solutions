#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        if (a <= 0 || b <= 0) {
            cout << "the length of rectangular's edges must be greater than 0" << endl;
        } else {
            cout << 2 * (a + b) << " " << a * b << endl;
        }
    }
    return 0;
}