#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> pre(N+1,0);
    for(int i=1;i<=N;i++){ long long v; if(scanf("%lld",&v)!=1) return 0; pre[i]=pre[i-1]^v; }
    long long ans=0;
    for(int b=0;b<30;b++){
        long long cnt[2]={0,0};
        for(int j=1;j<=N;j++){
            if(j-2>=0) cnt[(pre[j-2]>>b)&1]++;
            ans += cnt[((pre[j]>>b)&1)^1] * (1LL<<b);
        }
    }
    printf("%lld\n",ans);
    return 0;
}
