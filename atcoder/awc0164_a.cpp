#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    ll s = 0;
    for(int i=0;i<N-1;i++){
        int u,v; ll w; scanf("%d %d %lld",&u,&v,&w);
        s += w;
    }
    printf("%lld\n", s);
    return 0;
}
