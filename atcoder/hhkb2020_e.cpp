#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){
    int H,W; if(scanf("%d %d",&H,&W)!=2) return 0;
    vector<string> S(H);
    for(int i=0;i<H;i++){ char buf[2100]; scanf("%s",buf); S[i]=buf; }
    long long K=0;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) if(S[i][j]=='.') K++;
    int MX=(int)K+5; if(MX<(int)(H*W)+5) MX=(int)(H*W)+5;
    vector<long long> pw(MX+1); pw[0]=1;
    for(int i=1;i<=MX;i++) pw[i]=pw[i-1]*2%MOD;
    vector<vector<int>> hh(H,vector<int>(W,0)), vv(H,vector<int>(W,0));
    for(int i=0;i<H;i++){
        int j=0;
        while(j<W){ if(S[i][j]=='#'){j++;continue;} int k=j; while(k<W&&S[i][k]=='.')k++;
            for(int t=j;t<k;t++) hh[i][t]=k-j; j=k; }
    }
    for(int j=0;j<W;j++){
        int i=0;
        while(i<H){ if(S[i][j]=='#'){i++;continue;} int k=i; while(k<H&&S[k][j]=='.')k++;
            for(int t=i;t<k;t++) vv[t][j]=k-i; i=k; }
    }
    long long ans=0, pk=pw[K];
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) if(S[i][j]=='.'){
        int u=hh[i][j]+vv[i][j]-1;
        ans=(ans+pk-pw[K-u]+MOD)%MOD;
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
