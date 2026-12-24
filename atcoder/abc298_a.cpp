#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    bool good = false, poor = false;
    for (char c : S) { if (c == 'o') good = true; if (c == 'x') poor = true; }
    cout << ((good && !poor) ? "Yes" : "No") << "\n";
    return 0;
}
