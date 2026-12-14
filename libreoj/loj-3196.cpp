#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long pw(long long a,long long b){ long long r=1; a%=MOD; while(b){ if(b&1)r=r*a%MOD; a=a*a%MOD; b>>=1; } return r; }
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long n,k; cin>>n>>k;
    long long ans=1;
    for(long long i=0;i<n;i++){
        if(k&1){ ans=ans*2%MOD; k=(k+1)/2; }
        else { ans=(ans*2+1)%MOD; k=k/2; }
    }
    long long p2n=pw(2,n);
    long long label=(ans-p2n+1)%MOD;
    if(label<0) label+=MOD;
    cout<<label<<"\n";
    return 0;
}
// Time: O(n), Memory: O(1)
