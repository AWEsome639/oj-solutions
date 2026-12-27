#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll modpow(ll a,ll e,ll mod){
    ll r=1%mod; a%=mod;
    while(e){ if(e&1) r=r*a%mod; a=a*a%mod; e>>=1; }
    return r;
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int p; char buf[100];
        scanf("%d %s",&p,buf);
        string s=buf;
        int n=s.size();
        vector<vector<ll>> a(n, vector<ll>(n+1,0));
        for(int k=1;k<=n;k++){
            ll cur=1;
            for(int i=0;i<n;i++){
                a[k-1][i]=cur;
                cur=cur*k%p;
            }
            char ch=s[k-1];
            a[k-1][n]=(ch=='*')?0:(ch-'a'+1);
        }
        for(int col=0; col<n; col++){
            int piv=-1;
            for(int r=col;r<n;r++) if(a[r][col]!=0){ piv=r; break; }
            if(piv==-1) continue;
            if(piv!=col) swap(a[piv],a[col]);
            ll inv=modpow(a[col][col], p-2, p);
            for(int j=col;j<=n;j++) a[col][j]=a[col][j]*inv%p;
            for(int r=0;r<n;r++){
                if(r==col) continue;
                ll f=a[r][col];
                if(f==0) continue;
                for(int j=col;j<=n;j++){
                    a[r][j]=(a[r][j]-f*a[col][j])%p;
                    if(a[r][j]<0) a[r][j]+=p;
                }
            }
        }
        for(int i=0;i<n;i++){
            if(i) putchar(' ');
            printf("%lld", a[i][n]);
        }
        putchar('\n');
    }
    return 0;
}
