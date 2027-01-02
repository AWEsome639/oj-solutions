#include <bits/stdc++.h>
using namespace std;
int main(){
    long long G,M,D,K,V;
    if(scanf("%lld %lld %lld %lld %lld",&G,&M,&D,&K,&V)!=5) return 0;
    __int128 dist = (__int128)M - (__int128)G;
    bool ok;
    if((__int128)G <= (__int128)K*(__int128)D){
        // arrival time G/D ; need G/D <= dist/V  <=> G*V <= dist*D
        ok = (__int128)G*(__int128)V <= dist*(__int128)D;
    } else {
        __int128 t = (__int128)K + ((__int128)G - (__int128)K*(__int128)D);
        ok = t*(__int128)V <= dist;
    }
    printf("%s\n", ok?"Yes":"No");
    return 0;
}
