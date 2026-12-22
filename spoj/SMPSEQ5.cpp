#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n;
    vector<int> s(n);
    for(int i = 0; i < n; ++i) cin >> s[i];
    cin >> m;
    vector<int> q(m);
    for(int i = 0; i < m; ++i) cin >> q[i];
    vector<int> ans;
    int lim = min(n, m);
    for(int i = 0; i < lim; ++i)
        if(s[i] == q[i])
            ans.push_back(i+1);
    for(int i = 0; i < ans.size(); ++i) {
        if(i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}