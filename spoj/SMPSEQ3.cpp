#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> S(n);
    for(int i = 0; i < n; ++i) cin >> S[i];

    int m;
    cin >> m;
    unordered_set<int> Q;
    for(int i = 0; i < m; ++i) {
        int x; cin >> x;
        Q.insert(x);
    }

    vector<int> res;
    for(int i = 0; i < n; ++i) {
        if(Q.find(S[i]) == Q.end()) res.push_back(S[i]);
    }

    for(int i = 0; i < (int)res.size(); ++i) {
        if(i) cout << ' ';
        cout << res[i];
    }
    cout << '\n';
    return 0;
}