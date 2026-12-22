#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    string res;
    for (char c = 'a'; c <= 'z' && n > 0; ++c) {
        int use = min(m, n);
        res.append(use, c);
        n -= use;
    }
    cout << res << '\n';
    return 0;
}