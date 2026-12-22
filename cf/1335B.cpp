#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, a, b;
        cin >> n >> a >> b;
        string pattern = "";
        for (int i = 0; i < b; ++i)
            pattern += 'a' + i;
        string res = "";
        for (int i = 0; i < n; ++i)
            res += pattern[i % b];
        cout << res << '\n';
    }
    return 0;
}