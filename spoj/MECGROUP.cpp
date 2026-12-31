#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static ll C[61][61];
int main(){
    for(int i=0;i<=60;i++){C[i][0]=C[i][i]=1;for(int j=1;j<i;j++)C[i][j]=C[i-1][j-1]+C[i-1][j];}
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int B,G,t; if(scanf("%d %d %d",&B,&G,&t)!=3) return 0;
        ll ans=0;
        int lo=max(4,t-G), hi=min(B,t-1);
        for(int b=lo;b<=hi;b++){
            int g=t-b;
            if(g<1||g>G) continue;
            ans+=C[B][b]*C[G][g];
        }
        printf("%lld\n",ans);
    }
    return 0;
}
