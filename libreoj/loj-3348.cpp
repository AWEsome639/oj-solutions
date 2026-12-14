#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
const long long INV2 = (MOD+1)/2;

long long f(long long x){ x%=MOD; return x*(x+1)%MOD*INV2%MOD; }

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    vector<long long> h(n+1), w(n+1), P(n+1,0);
    for(int i=1;i<=n;i++) cin >> h[i];
    for(int i=1;i<=n;i++){ cin >> w[i]; P[i]=(P[i-1]+w[i])%MOD; }
    vector<int> L(n+1,0), R(n+1,n+1), stk;
    for(int i=1;i<=n;i++){
        while(!stk.empty() && h[stk.back()] >= h[i]) stk.pop_back();
        L[i] = stk.empty()?0:stk.back();
        stk.push_back(i);
    }
    stk.clear();
    for(int i=n;i>=1;i--){
        while(!stk.empty() && h[stk.back()] > h[i]) stk.pop_back();
        R[i] = stk.empty()?n+1:stk.back();
        stk.push_back(i);
    }
    long long ans=0;
    for(int i=1;i<=n;i++) ans=(ans + f(w[i])*f(h[i]))%MOD;
    for(int i=1;i<=n;i++){
        long long A=(P[i]-P[L[i]]+MOD)%MOD;
        long long B=(P[R[i]-1]-P[i-1]+MOD)%MOD;
        long long cross=(A*B%MOD - w[i]%MOD*w[i]%MOD + MOD)%MOD;
        ans=(ans + f(h[i])*cross)%MOD;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
