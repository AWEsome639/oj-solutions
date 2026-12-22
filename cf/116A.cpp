#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, a, b, curr = 0, mx = 0;
    cin >> n;
    for(int i = 0; i < n; ++i) {
        cin >> a >> b;
        curr = curr - a + b;
        mx = max(mx, curr);
    }
    cout << mx << endl;
    return 0;
}