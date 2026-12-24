#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R;
    if (!(cin >> R)) return 0;
    int ans;
    if (R < 100) ans = 100 - R;
    else if (R < 200) ans = 200 - R;
    else ans = 300 - R;
    cout << ans << "\n";
    return 0;
}
