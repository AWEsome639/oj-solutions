#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, G, B;
    string C;
    if (!(cin >> R >> G >> B >> C)) return 0;
    int ans;
    if (C == "Red") ans = min(G, B);
    else if (C == "Green") ans = min(R, B);
    else ans = min(R, G);
    cout << ans << "\n";
    return 0;
}
