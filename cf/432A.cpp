#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k, cnt = 0;
    cin >> n >> k;
    for (int i = 0, x; i < n; ++i) {
        cin >> x;
        if (x + k <= 5) ++cnt;
    }
    cout << cnt / 3 << endl;
    return 0;
}