#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, x;
    set<int> Q, ans;
    cin >> n;
    vector<int> S(n);
    for(int i = 0; i < n; ++i) cin >> S[i];
    cin >> m;
    for(int i = 0; i < m; ++i) {
        cin >> x;
        Q.insert(x);
    }
    for(int i = 0; i < n; ++i) {
        if(Q.count(S[i])) ans.insert(S[i]);
    }
    bool first = true;
    for(int y : ans) {
        if(!first) cout << " ";
        cout << y;
        first = false;
    }
    cout << endl;
    return 0;
}