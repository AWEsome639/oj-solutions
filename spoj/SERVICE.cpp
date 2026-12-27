#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll C[205][205];
static ll dp[205][205], ndp[205][205];
int main(){
    int nTest;
    if(scanf("%d",&nTest)!=1) return 0;
    const ll INF = (1LL<<60);
    while(nTest--){
        int L,N;
        scanf("%d %d",&L,&N);
        for(int i=1;i<=L;i++) for(int j=1;j<=L;j++) scanf("%lld",&C[i][j]);
        vector<int> r(N);
        for(int i=0;i<N;i++) scanf("%d",&r[i]);
        for(int a=0;a<=L;a++) for(int b=0;b<=L;b++) dp[a][b]=INF;
        int x=r[0];
        int base[3]={1,2,3};
        if(x==1 || x==2 || x==3){
            int id[2],c=0;
            for(int i=0;i<3;i++) if(base[i]!=x) id[c++]=base[i];
            dp[id[0]][id[1]]=0;
            dp[id[1]][id[0]]=0;
        } else {
            for(int k=0;k<3;k++){
                int id[2],c=0;
                for(int i=0;i<3;i++) if(i!=k) id[c++]=base[i];
                ll cost=C[base[k]][x];
                dp[id[0]][id[1]]=min(dp[id[0]][id[1]], cost);
                dp[id[1]][id[0]]=min(dp[id[1]][id[0]], cost);
            }
        }
        for(int i=1;i<N;i++){
            int cur=r[i-1], nx=r[i];
            for(int a=0;a<=L;a++) for(int b=0;b<=L;b++) ndp[a][b]=INF;
            for(int a=1;a<=L;a++){
                for(int b=1;b<=L;b++){
                    ll val=dp[a][b];
                    if(val>=INF) continue;
                    if(nx==cur){
                        if(val<ndp[a][b]) ndp[a][b]=val;
                    } else if(nx==a){
                        if(val<ndp[cur][b]) ndp[cur][b]=val;
                    } else if(nx==b){
                        if(val<ndp[a][cur]) ndp[a][cur]=val;
                    } else {
                        ll v1=val+C[cur][nx];
                        if(v1<ndp[a][b]) ndp[a][b]=v1;
                        ll v2=val+C[a][nx];
                        if(v2<ndp[cur][b]) ndp[cur][b]=v2;
                        ll v3=val+C[b][nx];
                        if(v3<ndp[a][cur]) ndp[a][cur]=v3;
                    }
                }
            }
            memcpy(dp,ndp,sizeof(dp));
        }
        ll ans=INF;
        for(int a=1;a<=L;a++) for(int b=1;b<=L;b++) if(dp[a][b]<ans) ans=dp[a][b];
        printf("%lld\n", ans);
    }
    return 0;
}
