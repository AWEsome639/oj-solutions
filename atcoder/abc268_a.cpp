#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    set<int> s;
    for (int i = 0; i < 5; ++i) { int x; if (!(cin >> x)) return 0; s.insert(x); }
    cout << s.size() << "\n";
    return 0;
}
