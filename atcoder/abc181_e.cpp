#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n,m; scanf("%d %d",&n,&m);
    vector<long long> h(n);
    for(int i=0;i<n;i++) scanf("%lld",&h[i]);
    vector<long long> w(m);
    for(int i=0;i<m;i++) scanf("%lld",&w[i]);
    sort(h.begin(),h.end());
    // pre[k] = sum of gaps for pairs fully inside h[0..k-1] using (0,1),(2,3)...
    vector<long long> pre(n+1,0);
    for(int k=1;k<=n;k++){
        pre[k]=pre[k-1];
        if(k%2==0) pre[k]+=h[k-1]-h[k-2];
    }
    // suf[k] = sum of gaps for pairs inside h[k..n-1] aligned from the right
    vector<long long> suf(n+2,0);
    for(int k=n-1;k>=0;k--){
        suf[k]=suf[k+1];
        if((n-1-k)%2==0 && k+1<n) { }
    }
    // recompute suf as pairs (n-1,n-2),(n-3,n-4)...
    for(int i=0;i<=n+1;i++) suf[i]=0;
    int cnt=0;
    for(int k=n-1;k>=0;k--){
        suf[k]=suf[k+1];
        if((n-1-k)%2==1 && k>=0) suf[k]+=h[k+1]-h[k];
    }
    long long best=-1;
    for(int i=0;i<m;i++){
        long long x=w[i];
        int p=(int)(lower_bound(h.begin(),h.end(),x)-h.begin());
        long long cost=pre[p]+suf[p];
        if(p%2==0){ if(p<n) cost+=h[p]-x; }
        else { cost+=x-h[p-1]; }
        if(best<0||cost<best) best=cost;
    }
    printf("%lld\n",best);
    return 0;
}
