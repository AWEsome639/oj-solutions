#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    if (!(cin >> S >> T)) return 0;
    auto dist = [](const string& s) {
        int a = s[0] - 'A', b = s[1] - 'A';
        int d = abs(a - b);
        return min(d, 5 - d);
    };
    cout << (dist(S) == dist(T) ? "Yes" : "No") << "\n";
    return 0;
}
