#include <bits/stdc++.h>
using namespace std;
int main() {
    int t, e;
    cin >> t;
    while (t--) {
        cin >> e;
        if (e <= 0)
            cout << "the length of square's edge must be greater than 0" << endl;
        else
            cout << 4 * e << " " << e * e << endl;
    }
    return 0;
}