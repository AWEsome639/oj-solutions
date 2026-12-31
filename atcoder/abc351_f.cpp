#include <bits/stdc++.h>
using namespace std;
long long A[400005], comp[400005];
int n; long long bitc[400005], bits[400005];
void addc(int i,long long v){for(;i<=n;i+=i&-i)bitc[i]+=v;}
void adds(int i,long long v){for(;i<=n;i+=i&-i)bits[i]+=v;}
long long qc(int i){long long s=0;for(;i>0;i-=i&-i)s+=bitc[i];return s;}
long long qs(int i){long long s=0;for(;i>0;i-=i&-i)s+=bits[i];return s;}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;i++){scanf("%lld",&A[i]);comp[i]=A[i];}
    sort(comp,comp+n);
    int m=unique(comp,comp+n)-comp;
    long long ans=0;
    for(int i=0;i<n;i++){
        int pos=lower_bound(comp,comp+m,A[i])-comp+1;
        long long c=qc(pos-1), s=qs(pos-1);
        ans+=A[i]*c-s;
        addc(pos,1); adds(pos,A[i]);
    }
    printf("%lld\n",ans);
    return 0;
}
