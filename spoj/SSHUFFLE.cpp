#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll f[61][61], g[61][61];
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    char A[65],B[65],C[65];
    while(T--){
        scanf("%s %s %s",A,B,C);
        int la=strlen(A), lb=strlen(B), lc=strlen(C);
        memset(f,0,sizeof(f));
        f[0][0]=1;
        for(int k=0;k<lc;k++){
            char ch=C[k];
            memset(g,0,sizeof(g));
            // next char taken from A
            for(int j=0;j<=lb;j++){
                ll s=0;
                for(int p=1;p<=la;p++){
                    s += f[p-1][j];
                    if(A[p-1]==ch) g[p][j]+=s;
                }
            }
            // next char taken from B
            for(int i=0;i<=la;i++){
                ll s=0;
                for(int q=1;q<=lb;q++){
                    s += f[i][q-1];
                    if(B[q-1]==ch) g[i][q]+=s;
                }
            }
            memcpy(f,g,sizeof(f));
        }
        ll ans=0;
        for(int i=0;i<=la;i++)
            for(int j=0;j<=lb;j++) ans+=f[i][j];
        printf("%lld\n",ans);
    }
    return 0;
}
