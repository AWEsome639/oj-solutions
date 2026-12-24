#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s1, s2;
    if (!(cin >> s1 >> s2)) return 0;
    bool a = (s1 == "sick");
    bool b = (s2 == "sick");
    int ans;
    if (a && b) ans = 1;
    else if (a && !b) ans = 2;
    else if (!a && b) ans = 3;
    else ans = 4;
    cout << ans << "\n";
    return 0;
}
