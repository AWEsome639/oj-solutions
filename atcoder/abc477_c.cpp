#include <cstdio>
#include <cstring>
const int INF = 1e9;
static char S[400005], T[15];
int f[400005];
int main(){
    int q; if(scanf("%d",&q)!=1) return 0;
    if(scanf("%s",S)!=1) return 0;
    if(scanf("%s",T)!=1) return 0;
    int n=0; while(S[n]) n++;
    int m=0; while(T[m]) m++;
    f[n+1]=INF;
    for(int i=n;i>=1;i--){
        int best=f[i+1];
        if(i+m-1<=n){
            bool ok=true;
            for(int j=0;j<m;j++) if(S[i-1+j]!=T[j]){ ok=false; break; }
            if(ok) best = i+m-1 < best ? i+m-1 : best;
        }
        f[i]=best;
    }
    while(q--){
        int L,R; scanf("%d %d",&L,&R);
        printf("%s\n", f[L]<=R ? "Yes":"No");
    }
    return 0;
}
