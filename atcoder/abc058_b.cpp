#include <bits/stdc++.h>
using namespace std;

// Restore the original password from O (odd positions) and E (even positions)
int main() {
    string O, E;
    cin >> O >> E;
    string res;
    size_t n = O.size(), m = E.size();
    for (size_t i = 0; i < n || i < m; ++i) {
        if (i < n) res += O[i];
        if (i < m) res += E[i];
    }
    cout << res << endl;
    return 0;
}
