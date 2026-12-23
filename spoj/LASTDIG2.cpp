#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string a;
        unsigned long long b;
        cin >> a >> b;

        int d = a.back() - '0';

        if (b == 0) {
            cout << 1 << '\n';
            continue;
        }

        int e;
        if (d == 0 || d == 1 || d == 5 || d == 6) {
            e = 1;
        } else if (d == 4 || d == 9) {
            e = (b % 2 == 1) ? 1 : 2;
        } else {
            e = b % 4;
            if (e == 0) e = 4;
        }

        int r = 1;
        while (e--) r = r * d % 10;
        cout << r << '\n';
    }
    return 0;
}
