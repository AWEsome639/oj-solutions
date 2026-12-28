#include <bits/stdc++.h>
using namespace std;

int main() {
    long long m;
    cin >> m;
    int ans = 0;
    while (m > 0) {
        ans++;
        m >>= 1;
    }
    cout << ans << "\n";
    return 0;
}
