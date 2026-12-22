#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, sum = 0, x, ans = 0;
    cin >> n;
    for(int i = 0; i < n; ++i) {
        cin >> x;
        sum += x;
    }
    for(int d = 1; d <= 5; ++d) {
        if( ((sum + d) % (n + 1)) != 1 ) ++ans;
    }
    cout << ans << endl;
    return 0;
}