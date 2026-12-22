#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    n = abs(n);
    if (n == 0) {
        cout << 1 << endl;
        return 0;
    }
    int ans = 0;
    while (n > 0) {
        if (n % 10 == 0) ++ans;
        n /= 10;
    }
    cout << ans << endl;
    return 0;
}