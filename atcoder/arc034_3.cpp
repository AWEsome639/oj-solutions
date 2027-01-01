#include <bits/stdc++.h>
using namespace std;
int main(){
    long long A,B;
    if(!(cin>>A>>B)) return 0;
    const long long MOD=1000000007LL;
    map<long long,long long> ex;
    for(long long k=B+1;k<=A;k++){
        long long t=k;
        for(long long p=2;p*p<=t;p++){
            if(t%p==0){ long long c=0; while(t%p==0){t/=p;c++;} ex[p]+=c; }
        }
        if(t>1) ex[t]+=1;
    }
    long long ans=1;
    for(auto &kv:ex) ans = ans * ((kv.second+1)%MOD) % MOD;
    cout<<ans<<endl;
    return 0;
}
