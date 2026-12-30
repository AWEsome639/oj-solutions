#include <cstdio>
#include <vector>
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    std::vector<int> lo(k+1,1), hi(k+1,n); std::vector<char> forced(n+1,0);
    for(int i=1;i<=k;i++){
        char c[4]; int p;
        if(scanf("%3s %d",c,&p)!=2) return 0;
        if(c[0]=='L'){ lo[i]=p; hi[i]=n; } else { lo[i]=1; hi[i]=p; }
        forced[p]=1;
    }
    long long ans=1;
    for(int j=1;j<=n;j++){
        if(forced[j]) continue;
        long long cnt=0;
        for(int i=1;i<=k;i++) if(lo[i]<=j && j<=hi[i]) cnt++;
        ans=ans*(cnt%998244353LL)%998244353LL;
    }
    printf("%lld\n",ans);
    return 0;
}
