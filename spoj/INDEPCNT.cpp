#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD=1000000007;
static ll cnt[61][4];
static ll inv_[65];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    vector<int> qs(T); int mx=0;
    for(int i=0;i<T;i++){ scanf("%d",&qs[i]); if(qs[i]>mx) mx=qs[i]; }
    for(int i=1;i<=64;i++){ // modular inverse of small ints
        ll base=i, e=MOD-2, r=1; base%=MOD;
        while(e){ if(e&1) r=r*base%MOD; base=base*base%MOD; e>>=1; }
        inv_[i]=r;
    }
    cnt[1][3]=1; // a=1,b=1 for single node (index s = a*2+b = 3)
    for(int n=2;n<=mx;n++){
        static ll dp[61][2][2]; memset(dp,0,sizeof(dp));
        dp[0][0][0]=1;
        for(int s=1;s<=n-1;s++){
            for(int st=0;st<4;st++){
                ll c=cnt[s][st]; if(c==0) continue;
                int aa=st>>1, bb=st&1;
                int fb=(bb==0)?1:0;              // child with b=0
                int fc=(aa==bb)?1:0;             // child with C=0 (a==b)
                static ll nd[61][2][2];
                memset(nd,0,sizeof(nd));
                for(int tot=0;tot<=n-1;tot++) for(int f1=0;f1<2;f1++) for(int f2=0;f2<2;f2++){
                    ll v=dp[tot][f1][f2]; if(!v) continue;
                    ll w=1; int k=0;
                    for(int tot2=tot;;tot2+=s){
                        nd[tot2][f1|(k?fb:0)][f2|(k?fc:0)]=(nd[tot2][f1|(k?fb:0)][f2|(k?fc:0)]+v*w)%MOD;
                        k++;
                        if(tot+k*s>n-1) break;
                        w=w*((c+k-1)%MOD)%MOD*inv_[k]%MOD;
                    }
                }
                memcpy(dp,nd,sizeof(dp));
            }
        }
        for(int f1=0;f1<2;f1++) for(int f2=0;f2<2;f2++){
            ll v=dp[n-1][f1][f2]; if(!v) continue;
            int a=1-f1, b=1-f2;
            cnt[n][a*2+b]=(cnt[n][a*2+b]+v)%MOD;
        }
    }
    for(int i=0;i<T;i++){
        int n=qs[i]; ll r=(cnt[n][1]+cnt[n][2])%MOD;
        printf("%lld\n",r);
    }
    return 0;
}
