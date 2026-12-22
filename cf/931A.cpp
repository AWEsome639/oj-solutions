#include <bits/stdc++.h>
using namespace std;
int main() {
    int a, b;
    cin >> a >> b;
    int d = abs(a - b);
    int x = (d + 1) / 2;
    int y = d / 2;
    int ans = x * (x + 1) / 2 + y * (y + 1) / 2;
    cout << ans << endl;
    return 0;
}