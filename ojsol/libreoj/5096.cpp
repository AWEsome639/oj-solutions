#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int u; cin >> u;
    while(u--){
        int n; cin >> n;
        vector<long long> a(n+1,0);
        long long xr=0;
        for(int i=1;i<=n;i++){
            cin >> a[i];
            long long d=a[i]-a[i-1];
            if((i&1)==(n&1)) xr^=d;
        }
        cout << (xr!=0 ? "TAK" : "NIE") << '\n';
    }
    return 0;
}
