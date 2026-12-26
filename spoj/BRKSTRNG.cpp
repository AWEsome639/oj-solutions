#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll dp[1005][1005];
static int opt[1005][1005];
int main(){
    int N,M;
    while(scanf("%d %d",&N,&M)==2){
        int K=M+2;
        vector<ll> p(K);
        p[0]=0;
        for(int i=1;i<=M;i++) scanf("%lld",&p[i]);
        p[M+1]=N;
        for(int i=0;i+1<K;i++){
            dp[i][i+1]=0;
            opt[i][i+1]=i;
        }
        for(int len=2;len<K;len++){
            for(int i=0;i+len<K;i++){
                int j=i+len;
                ll best=LLONG_MAX;
                int bk=-1;
                int lo=opt[i][j-1], hi=opt[i+1][j];
                if(lo<i+1) lo=i+1;
                if(hi>j-1) hi=j-1;
                for(int k=lo;k<=hi;k++){
                    ll val=dp[i][k]+dp[k][j];
                    if(val<best){ best=val; bk=k; }
                }
                dp[i][j]=best + (p[j]-p[i]);
                opt[i][j]=bk;
            }
        }
        printf("%lld\n", dp[0][K-1]);
    }
    return 0;
}
