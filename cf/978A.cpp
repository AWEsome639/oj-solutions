#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n), res;
    unordered_set<int> seen;
    for(int i=0;i<n;++i) cin >> a[i];
    for(int i=n-1;i>=0;--i) {
        if(!seen.count(a[i])) {
            res.push_back(a[i]);
            seen.insert(a[i]);
        }
    }
    reverse(res.begin(), res.end());
    cout << res.size() << "\n";
    for(auto x : res) cout << x << " ";
    return 0;
}