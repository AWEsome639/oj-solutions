#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long T; if(scanf("%d %lld",&N,&T)!=2) return 0;
    long long tot=0;
    for(int i=0;i<N;i++){ long long a,c; scanf("%lld %lld",&a,&c); if(a<T) tot+=(T-a)*c; }
    printf("%lld\n",tot);
    return 0;
}
