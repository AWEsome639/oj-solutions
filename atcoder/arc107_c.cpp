#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int par[55];
int f(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
void u(int a,int b){a=f(a);b=f(b);if(a!=b)par[a]=b;}
int main(){
    int N; long long K; if(scanf("%d %lld",&N,&K)!=2) return 0;
    vector<vector<long long>> a(N,vector<long long>(N));
    for(int i=0;i<N;i++)for(int j=0;j<N;j++)scanf("%lld",&a[i][j]);
    long long ans=1;
    for(int i=0;i<N;i++)par[i]=i;
    for(int x=0;x<N;x++)for(int y=x+1;y<N;y++){
        bool ok=true;
        for(int i=0;i<N;i++) if(a[i][x]+a[i][y]>K){ok=false;break;}
        if(ok)u(x,y);
    }
    vector<long long> cnt(N,0);
    for(int i=0;i<N;i++)cnt[f(i)]++;
    for(int i=0;i<N;i++){long long c=cnt[i];for(long long t=2;t<=c;t++)ans=ans*t%MOD;}
    for(int i=0;i<N;i++)par[i]=i;
    for(int x=0;x<N;x++)for(int y=x+1;y<N;y++){
        bool ok=true;
        for(int i=0;i<N;i++) if(a[x][i]+a[y][i]>K){ok=false;break;}
        if(ok)u(x,y);
    }
    vector<long long> cnt2(N,0);
    for(int i=0;i<N;i++)cnt2[f(i)]++;
    for(int i=0;i<N;i++){long long c=cnt2[i];for(long long t=2;t<=c;t++)ans=ans*t%MOD;}
    printf("%lld\n",ans%MOD);
    return 0;
}
