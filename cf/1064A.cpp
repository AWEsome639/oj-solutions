#include <bits/stdc++.h>
using namespace std;
int main() {
    int a, b, c;
    cin >> a >> b >> c;
    int mx = max({a, b, c});
    int sum = a + b + c;
    int res = max(0, 2 * mx - sum + 1);
    cout << res << endl;
    return 0;
}