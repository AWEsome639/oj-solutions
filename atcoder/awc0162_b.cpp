#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N; ll X; if(scanf("%d %lld",&N,&X)!=2) return 0;
    ll ans = 0;
    for(int i=0;i<N;i++){
        ll a,b; scanf("%lld %lld",&a,&b);
        if(a < X && b > 0) ans += b;
    }
    printf("%lld\n", ans);
    return 0;
}
