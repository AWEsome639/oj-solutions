#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> x(n);
        for (int i = 0; i < n; ++i) cin >> x[i];
        set<int> ds;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                ds.insert(abs(x[i] - x[j]));
        cout << ds.size() << "\n";
    }
    return 0;
}