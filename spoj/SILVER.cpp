#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        int cuts = 0;
        // Number of pieces needed is floor(log2(n)) + 1.
        // Each cut increases the number of pieces by one.
        while (n > 1) {
            n >>= 1;
            ++cuts;
        }
        cout << cuts << '\n';
    }

    return 0;
}
