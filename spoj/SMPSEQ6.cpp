#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> S(n+1), Q(n+1);
    for(int i=1;i<=n;++i) cin >> S[i];
    for(int i=1;i<=n;++i) cin >> Q[i];
    vector<int> ans;
    for(int i=1;i<=n;++i) {
        bool ok = false;
        int l = max(1, i-x), r = min(n, i+x);
        for(int j=l;j<=r;++j) {
            if(S[i]==Q[j]) {
                ok = true;
                break;
            }
        }
        if(ok) ans.push_back(i);
    }
    for(int i=0;i<ans.size();++i) {
        if(i) cout << ' ';
        cout << ans[i];
    }
    cout << endl;
    return 0;
}