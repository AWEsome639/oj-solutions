#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L, R;
    if (!(cin >> L >> R)) return 0;
    if (L == 1 && R == 0) cout << "Yes\n";
    else if (L == 0 && R == 1) cout << "No\n";
    else cout << "Invalid\n";
    return 0;
}
