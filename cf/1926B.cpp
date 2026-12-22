#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while(t--) {
        int n; cin >> n;
        vector<string> grid(n);
        for(int i=0; i<n; ++i) cin >> grid[i];
        set<int> cnt;
        for(int i=0; i<n; ++i) {
            int ones = count(grid[i].begin(), grid[i].end(), '1');
            if(ones) cnt.insert(ones);
        }
        if(cnt.size() == 1) cout << "SQUARE\n";
        else cout << "TRIANGLE\n";
    }
    return 0;
}