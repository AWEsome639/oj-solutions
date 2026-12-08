#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int N; ll S;
    if(scanf("%d %lld",&N,&S)!=2)return 0;
    ll best=(ll)4e18, ans=0;
    for(int i=0;i<N;i++){
        ll C,Y;
        if(scanf("%lld %lld",&C,&Y)!=2) return 0;
        best=min(best+S, C);
        ans+=best*Y;
    }
    printf("%lld\n", ans);
    return 0;
}
