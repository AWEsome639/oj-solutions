#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll a[22], N, M, best;
static void rec(int i, ll sum){
    if(sum>best) best=sum;
    if(i==(int)N) return;
    for(int j=i;j<(int)N;j++){
        if(sum+a[j]<=M) rec(j+1, sum+a[j]);
    }
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        scanf("%lld %lld",&N,&M);
        for(int i=0;i<N;i++) scanf("%lld",&a[i]);
        /* prune: put big first so the few large ones get explored early */
        sort(a,a+N,greater<ll>());
        best=0;
        rec(0,0);
        printf("%lld\n",best);
    }
    return 0;
}
