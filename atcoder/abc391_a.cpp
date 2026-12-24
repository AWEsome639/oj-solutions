#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string D;
    if (!(cin >> D)) return 0;
    string ans;
    if (D == "N") ans = "S";
    else if (D == "S") ans = "N";
    else if (D == "E") ans = "W";
    else if (D == "W") ans = "E";
    else if (D == "NE") ans = "SW";
    else if (D == "SW") ans = "NE";
    else if (D == "NW") ans = "SE";
    else ans = "NW";
    cout << ans << "\n";
    return 0;
}
