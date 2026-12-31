#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
long long pw(long long b,long long e){long long r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    map<long long,int> maxp;
    for(int i=0;i<n;i++){
        long long x=a[i];
        for(long long p=2;p*p<=x;p++){
            if(x%p==0){int c=0; while(x%p==0){x/=p;c++;} maxp[p]=max(maxp[p],c);}
        }
        if(x>1) maxp[x]=max(maxp[x],1);
    }
    long long lcm=1;
    for(auto &kv: maxp) lcm=lcm*pw(kv.first,kv.second)%MOD;
    long long ans=0;
    for(int i=0;i<n;i++) ans=(ans+lcm*pw(a[i]%MOD,MOD-2))%MOD;
    printf("%lld\n",ans);
    return 0;
}
