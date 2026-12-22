#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> res;
        int p = 1;
        while (n) {
            int d = n % 10;
            if (d) res.push_back(d * p);
            n /= 10;
            p *= 10;
        }
        cout << res.size() << "\n";
        for (int x : res) cout << x << " ";
        cout << "\n";
    }
    return 0;
}