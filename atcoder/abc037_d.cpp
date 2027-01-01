#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){
    int H,W; if(scanf("%d %d",&H,&W)!=2) return 0;
    int n=H*W;
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    vector<int> idx(n);
    for(int i=0;i<n;i++) idx[i]=i;
    sort(idx.begin(), idx.end(), [&](int x,int y){ return a[x]>a[y]; });
    vector<long long> dp(n,1);
    for(int t=0;t<n;t++){
        int i=idx[t]; int r=i/W, c=i%W;
        long long s=1;
        int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
        for(int d=0;d<4;d++){
            int nr=r+dr[d], nc=c+dc[d];
            if(nr<0||nr>=H||nc<0||nc>=W) continue;
            int j=nr*W+nc;
            if(a[j]>a[i]) s=(s+dp[j])%MOD;
        }
        dp[i]=s;
    }
    long long ans=0;
    for(int i=0;i<n;i++) ans=(ans+dp[i])%MOD;
    printf("%lld\n",ans);
    return 0;
}
