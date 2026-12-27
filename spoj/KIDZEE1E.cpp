#include <bits/stdc++.h>
using namespace std;

// Sort 3 numbers for each test case
int main() {
    int T;
    cin >> T;
    for (int k = 1; k <= T; ++k) {
        int a[3];
        cin >> a[0] >> a[1] >> a[2];
        sort(a, a + 3);
        cout << "Case " << k << ": " << a[0] << " " << a[1] << " " << a[2] << endl;
    }
    return 0;
}
